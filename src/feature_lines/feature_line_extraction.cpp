#pragma once
#include "feature_line_extraction.h"
#include "geometry.h"
#include "mesh_explicit.h"
#include <vector>
#include <unordered_set>

namespace btm::feature_lines
{
    static int chooseNextVertexAlongDirection(int currentVertex, int previousVertex, const btm::math::dvec3& direction, const btm::mesh::IMeshSource& mesh)
    {
        const auto neighbors = mesh.vertex_incident_vertices(currentVertex);
        if (neighbors.empty())
            return -1;

        const btm::math::dvec3& p0 = mesh.vertex(currentVertex)->position;

        double bestScore = -std::numeric_limits<double>::infinity();
        int bestNeighbor = -1;

        for (int nv : neighbors) {
            if (nv == previousVertex)
                continue;
            const btm::math::dvec3& p1 = mesh.vertex(nv)->position;
            btm::math::dvec3 edge = p1 - p0;

            double len = edge.length();
            if (len <= 1e-12)
                continue;

            btm::math::dvec3 edgeDir = edge / len;
            double score = btm::math::dot(edgeDir, direction); // alignment with principal direction

            if (score > bestScore) {
                bestScore = score;
                bestNeighbor = nv;
            }
        }

        // Require positive alignment to avoid going backwards or sideways
        if (bestScore <= 0.0)
            return -1;

        return bestNeighbor;
    }

    FeatureLineExtractor::FeatureLineExtractor(const btm::mesh::IMeshSource& mesh, const btm::curvature::CurvatureField& curvature,
        const FeatureLineParameters& params) : m_mesh(mesh), m_curvature(curvature), m_params(params) {
        num_vertices = static_cast<int>(mesh.num_vertices());
    }

    // --- Public API ---------------------------------------------------------
    std::vector<RawFeatureLine> FeatureLineExtractor::extractRidges()
    {
        // Extract only ridge lines
        std::vector<RawFeatureLine> lines;

        const int V = static_cast<int>(m_mesh.num_vertices());

        std::vector<bool> visited(V, false);

        for (int v = 0; v < V; ++v) {
            if (visited[v])
                continue;
            if (!isRidgeVertex(v))
                continue;

            RawFeatureLine line = traceCurvatureLine(v, /*ridge=*/true);
            if (!line.empty()) {
                // Mark vertices of this line as visited to avoid duplicates
                for (int idx : line.vertexIndices) {
                    visited[idx] = true;
                }

                lines.push_back(std::move(line));
            }
        }

        return lines;
    }

    // Extract only valley lines
    std::vector<RawFeatureLine> FeatureLineExtractor::extractValleys()
    {
        std::vector<RawFeatureLine> lines;

        const int V = static_cast<int>(m_mesh.num_vertices());

        std::vector<bool> visited(V, false);

        for (int v = 0; v < V; ++v) {
            if (!isValleyVertex(v))
                continue;
            if (visited[v])
                continue;

            RawFeatureLine line = traceCurvatureLine(v, /*ridge=*/false);
            if (!line.empty()) {
                for (int idx : line.vertexIndices) {
                    visited[idx] = true;
                }

                lines.push_back(std::move(line));
            }
        }

        return lines;
    }

    // Extract sharp creases (dihedral-angle based)
    std::vector<RawFeatureLine> FeatureLineExtractor::extractCreases()
    {
        std::vector<int> creaseEdges;
        const int E = static_cast<int>(m_mesh.num_edges()); // m_mesh.adjacency.edgeVertices.size());
        for (int e = 0; e < E; ++e) {
            double angle = computeDihedralAngle(e);
            if (angle >= m_params.dihedralAngleThreshold)
                creaseEdges.push_back(e);
        }

        return buildCreaseLines(creaseEdges);
    }

    // Extract everything
    std::vector<RawFeatureLine> FeatureLineExtractor::extractAll() {
        std::vector<RawFeatureLine> all;
        auto ridges = extractRidges();
        auto valleys = extractValleys();
        auto creases = extractCreases();

        all.insert(all.end(), ridges.begin(), ridges.end());
        all.insert(all.end(), valleys.begin(), valleys.end());
        all.insert(all.end(), creases.begin(), creases.end());

        return all;
    }

    // Ridge/valley tracing from a seed vertex
    RawFeatureLine FeatureLineExtractor::traceCurvatureLine(int seedVertex, bool ridge)
    {
        RawFeatureLine line;

        if (seedVertex < 0 || seedVertex >= static_cast<int>(m_mesh.num_vertices()))
            return line;

        // Check seed validity
        if (ridge && !isRidgeVertex(seedVertex)) {
            // odprintf("return point 1");
            return line;
        }
        if (!ridge && !isValleyVertex(seedVertex)) {
            // odprintf("return point 2");
            return line;
        }

        // Forward and backward tracing to get a full polyline
        auto traceOneSide = [&](int startVertex, bool forward) -> std::vector<int> {
            std::vector<int> path;
            int current = startVertex;
            int previous = -1; // No previous vertex at the start
            std::unordered_set<int> visited;
            for (int step = 0; step < m_params.maxTraceSteps; ++step) {
                path.push_back(current);

                const btm::math::dvec3& d1 = m_curvature[current].kmin_dir;
                btm::math::dvec3 dir = forward ? d1 : (d1 * -1.0);

                int next = chooseNextVertexAlongDirection(current, previous, dir, m_mesh);
                if (next < 0)
                    break;

                // Stop if next vertex no longer satisfies ridge/valley criteria
                if (ridge && !isRidgeVertex(next))
                    break;
                if (!ridge && !isValleyVertex(next))
                    break;
                
                // Stop if next vertex has already been visited
                if (visited.find(next) != visited.end())
                    break;
                visited.insert(next);

                previous = current;
                current = next;
                //path.push_back(current);
            }

            return path;
            };
        // Trace forward and backward
        std::vector<int> forwardPath = traceOneSide(seedVertex, true);
        std::vector<int> backwardPath = traceOneSide(seedVertex, false);

        // Combine: backward (reversed, excluding seed) + forward
        if (!forwardPath.empty()) {
            // backwardPath starts at seed; we skip its first element to avoid duplication
            for (int i = static_cast<int>(backwardPath.size()) - 1; i >= 1; --i)
                line.vertexIndices.push_back(backwardPath[i]);

            for (int v : forwardPath)
                line.vertexIndices.push_back(v);
        }

        // Enforce minimum size
        if (static_cast<int>(line.vertexIndices.size()) < m_params.minLineSize)
            line.vertexIndices.clear();

        return line;
    }

    // Check if vertex satisfies ridge/valley criteria
    bool FeatureLineExtractor::isRidgeVertex(int v) const {
        if (v < 0 || v >= num_vertices)
            return false;

        double k = m_curvature[v].kmax;
        return std::abs(k) > m_params.ridge_threshold && k > 0.0;
    }
    bool FeatureLineExtractor::isValleyVertex(int v) const {
        if (v < 0 || v >= num_vertices)
            return false;

        double k = m_curvature[v].kmax;
        return std::abs(k) > m_params.valley_threshold && k < 0.0;
    }

    // Compute dihedral angle for an edge
    double FeatureLineExtractor::computeDihedralAngle(int edgeIndex) const {
        // const auto& e = m_mesh.edge(edgeIndex);
        const auto ef = m_mesh.edge_incident_faces(edgeIndex);

        int f0 = ef[0]; // face 0
        int f1 = ef[1]; // face 1

        // Boundary edge: no dihedral (or treat as 0)
        if (f0 < 0 || f1 < 0) {
            // odprintf("Warning: Edge %d is a boundary edge; dihedral angle
            // undefined. Returning 0.\n", edgeIndex);
            return 0.0;
        }

        const btm::math::dvec3& n0 = m_mesh.face(f0)->normal;
        const btm::math::dvec3& n1 = m_mesh.face(f1)->normal;

        double dihedral = btm::geometry::dihedralAngle(n0, n1);
        return btm::math::rtd<double>(dihedral);
    }

    // Build crease lines from marked edges
    std::vector<RawFeatureLine> FeatureLineExtractor::buildCreaseLines(const std::vector<int>& creaseEdges)
    {
        std::vector<RawFeatureLine> lines;

        const int E = static_cast<int>(m_mesh.num_edges());
        std::vector<bool> edgeUsed(E, false);

        // Mark crease edges
        for (int e : creaseEdges)
            if (e >= 0 && e < E)
                edgeUsed[e] = false; // will be used as "available"

        // Build vertex -> incident crease edges map
        std::vector<std::vector<int>> vertexToCreaseEdges(m_mesh.num_vertices());
        for (int e : creaseEdges) {
            const auto& ev = m_mesh.edge(e);
            vertexToCreaseEdges[ev->v0()].push_back(e);
            vertexToCreaseEdges[ev->v1()].push_back(e);
        }

        // Helper: get next edge from a vertex that is still unused
        auto getUnusedEdgeFromVertex = [&](int v) -> int {
            for (int e : vertexToCreaseEdges[v]) {
                if (!edgeUsed[e])
                    return e;
            }
            return -1;
            };

        // For each crease edge, grow a polyline
        for (int eStart : creaseEdges) {
            if (edgeUsed[eStart])
                continue;

            RawFeatureLine line;

            const auto& evStart = m_mesh.edge(eStart);
            int vA = evStart->v0();
            int vB = evStart->v1();

            // We will grow from both ends
            auto growSide = [&](int startVertex, int otherVertex,
                std::vector<int>& outVertices) {
                    int currentVertex = startVertex;
                    int prevVertex = otherVertex;

                    while (true) {
                        outVertices.push_back(currentVertex);

                        int nextEdge = -1;
                        for (int e : vertexToCreaseEdges[currentVertex]) {
                            if (edgeUsed[e])
                                continue;

                            const auto& ev = m_mesh.edge(e);
                            int v0 = ev->v0();
                            int v1 = ev->v1();

                            int nextVertex = (v0 == currentVertex) ? v1
                                : (v1 == currentVertex) ? v0
                                : -1;

                            if (nextVertex < 0 || nextVertex == prevVertex)
                                continue;

                            nextEdge = e;
                            prevVertex = currentVertex;
                            currentVertex = nextVertex;
                            edgeUsed[e] = true;
                            break;
                        }

                        if (nextEdge < 0)
                            break;
                    }
                };

            // Mark starting edge as used
            edgeUsed[eStart] = true;

            std::vector<int> leftVertices;
            std::vector<int> rightVertices;

            growSide(vA, vB, leftVertices);
            growSide(vB, vA, rightVertices);

            // Combine: left (reversed) + right
            RawFeatureLine fl;
            for (int i = static_cast<int>(leftVertices.size()) - 1; i >= 0; --i)
                fl.vertexIndices.push_back(leftVertices[i]);
            for (int v : rightVertices)
                fl.vertexIndices.push_back(v);
        }

        return lines;
    }
} // namespace btm