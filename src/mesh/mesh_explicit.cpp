#pragma once

#undef min
#undef max

#include "mesh_explicit.h"

#include "triangle.h"
#include "geometry.h"

#include <queue>
#include <algorithm>

namespace btm::mesh {
    void MeshExplicit::generate_edges() {
        edges.clear();
        edges_keys.clear();
        _UINT32 face_count = 0;
        size_t num_faces = faces.size();
        for (_UINT32 f = 0; f < num_faces; ++f) {
            FaceExplicit& face = faces[f];
            _UINT32 vs[3] = { face.v0, face.v1, face.v2 };
            for (int i = 0; i < 3; ++i) {
                _UINT32 v0 = vs[i];
                _UINT32 v1 = vs[(i + 1) % 3];
                edge_key desc = make_edge_key(v0, v1);
                auto it = edges.find(desc);
                if (it == edges.end()) {
                    edges[desc] = EdgeExplicit(v0, v1);
                    edges_keys.push_back(desc);  // Store the edge key for sequential access
                }
                edges[desc].add_incident_face(f);
            }
        }
    }

    double MeshExplicit::compute_angle_sum(size_t vertex_index) {
        double angle_sum = 0;
        VertexAdjacency& va = vertex_adjacency[vertex_index];
        for (size_t j = 0; j < va.incident_faces.size(); ++j) {
            FaceExplicit& face = faces[va.incident_faces[j]];
            angle_sum += face.angle(vertex_index);
        }
        return angle_sum;
    }

    void MeshExplicit::calculate_vertex_normals() {
        // for all vertices
        size_t num_vertices = vertices.size();
        for (size_t i = 0; i < num_vertices; ++i) {
            VertexExplicit& vertex = vertices[i];
            btm::math::dvec3 norm = btm::math::dvec3(0, 0, 0);
            // for all incident faces of vertex i
            VertexAdjacency& va = vertex_adjacency[i];
            size_t incident_face_count = va.incident_faces.size();
            for (size_t j = 0; j < incident_face_count; ++j) {
                FaceExplicit& face = faces[va.incident_faces[j]];
                norm += face.normal;
            }
            // Normalize the normal vector
            vertex.normal = norm.normalize();
        }
    }

    // Compute vertex normals based on face normals and corner angles
    // area_sums and angle_sums as well
    void MeshExplicit::compute_vertex_attributes() {
        // for all vertices
        size_t num_vertices = vertices.size();
        for (size_t i = 0; i < num_vertices; ++i) {
            VertexExplicit& vertex = vertices[i];
            btm::math::dvec3 norm = btm::math::dvec3(0, 0, 0);
            double sum_area = 0;
            double sum_angle = 0;
            // for all incident faces of vertex i
            VertexAdjacency& va = vertex_adjacency[i];
            size_t incident_face_count = va.incident_faces.size();
            for (size_t j = 0; j < incident_face_count; ++j) {
                FaceExplicit& face = faces[va.incident_faces[j]];
                double a0 = face.angle(i);
                norm += face.normal;
                sum_area += face.area;
                sum_angle += a0;
            }
            // set the vertex attributes
            // Normalize the normal vector
            vertex.normal = norm.normalize();
            vertex.area_sum = sum_area;
            vertex.angle_sum = sum_angle;
        }
    }

    void MeshExplicit::calculate_face_normals() {
        for (auto& face : faces) {
            const auto& v0 = vertices[face.v0].position;
            const auto& v1 = vertices[face.v1].position;
            const auto& v2 = vertices[face.v2].position;
            btm::math::dvec3 edge1 = v1 - v0;
            btm::math::dvec3 edge2 = v2 - v0;
            face.normal = edge1.cross(edge2).normalize();
        }
    }

    void MeshExplicit::calculate_face_attributes() {
        for (auto& face : faces) {
            const auto& v0 = vertices[face.v0].position;
            const auto& v1 = vertices[face.v1].position;
            const auto& v2 = vertices[face.v2].position;
            btm::math::dvec3 edge1 = v1 - v0;
            btm::math::dvec3 edge2 = v2 - v0;
            face.normal = edge1.cross(edge2).normalize();
            face.center = (v0 + v1 + v2) / 3.0;
            face.area = edge1.cross(edge2).length() * 0.5;
        }
    }

    void MeshExplicit::compute_voronoi_areas() {
        // for all vertices
        size_t num_vertices = vertices.size();
        for (size_t i = 0; i < num_vertices; ++i) {
            VertexExplicit& vertex = vertices[i];
            double area_mixed = 0;
            btm::math::dvec3& P = vertex.position;
            // for each incident face of vertex i, compute the Voronoi area contribution
            VertexAdjacency& va = vertex_adjacency[i];
            for (size_t j = 0; j < va.incident_faces.size(); ++j) {
                _UINT32 face_id = va.incident_faces[j];
                FaceExplicit& face = faces[face_id];
                int v1, v2;
                opposite_vertices(face, i, v1, v2);
                btm::math::dvec3 v1p = vertices[v1].position;
                btm::math::dvec3 v2p = vertices[v2].position;
                btm::math::dvec3 PR = v2p - P;
                btm::math::dvec3 PQ = v1p - P;
                btm::math::dvec3 QR = v2p - v1p;

                // Total area of this triangle (calculating it is faster than using the precomputed face area due to cache locality)
                double area_tri = 0.5 * PQ.cross(PR).length();
                // Check if triangle is obtuse
                bool is_obtuse = PQ.dot(PR) < 0 || (-PQ).dot(QR) < 0 || (-PR).dot(-QR) < 0;
                if (!is_obtuse) {
                    // Voronoi Area using cotangent weights
                    double cot_alpha = PQ.dot(PR) / PQ.cross(PR).length();
                    double cot_beta = (-PQ).dot(QR) / (-PQ).cross(QR).length();
                    area_mixed += (cot_alpha * PR.length() * PR.length() +
                        cot_beta * PQ.length() * PQ.length()) /
                        8.0;
                }
                else {
                    // Angle at Q or R is obtuse
                    area_mixed += area_tri / 4.0;
                }
            }
            // Store the computed Voronoi area in the vertex's voronoi area attribute
            vertex.voronoi_area = area_mixed;
        }
    }

    // Given a face and a vertex index, find the two other vertices of the face
    void MeshExplicit::opposite_vertices(const FaceExplicit& face, _UINT32 vertex_index, int& i1, int& i2) const {
        if (face.v0 == vertex_index) {
            i1 = face.v1;
            i2 = face.v2;
        }
        else if (face.v1 == vertex_index) {
            i1 = face.v2;
            i2 = face.v0;
        }
        else if (face.v2 == vertex_index) {
            i1 = face.v0;
            i2 = face.v1;
        }
        else {
#ifdef _DEBUG
            throw std::runtime_error("Vertex index not found in face");
#endif
        }
    }

    double MeshExplicit::average_edge_length() const {
        return m_average_edge_length;
    }

    void MeshExplicit::adjacent_faces(_UINT32 face, FaceAdjacency& out_faces) const {
        FaceExplicit const& f = faces[face];
        edge_key e0 = make_edge_key(f.v0, f.v1);
        edge_key e1 = make_edge_key(f.v1, f.v2);
        edge_key e2 = make_edge_key(f.v2, f.v0);

        auto& fc1 = edges.find(e0)->second.incident_faces; // adjacent faces across edge e0
        auto& fc2 = edges.find(e1)->second.incident_faces; // adjacent faces across edge e1
        auto& fc3 = edges.find(e2)->second.incident_faces; // adjacent faces across edge e2

        out_faces.clear();
        if (fc1[0] != face) out_faces.add_neighbor_face(fc1[0]);
        else if (fc1[1] >= 0 && fc1[1] != face) out_faces.add_neighbor_face(fc1[1]);
        if (fc2[0] != face) out_faces.add_neighbor_face(fc2[0]);
        else if (fc2[1] >= 0 && fc2[1] != face) out_faces.add_neighbor_face(fc2[1]);
        if (fc3[0] != face) out_faces.add_neighbor_face(fc3[0]);
        else if (fc3[1] >= 0 && fc3[1] != face) out_faces.add_neighbor_face(fc3[1]);
    }

    void MeshExplicit::recalculateMesh() {
        double total_edge_length = 0.0;
        for (const auto& edge_pair : edges) {
            const EdgeExplicit& edge = edge_pair.second;
            int vv0 = edge.v0();
            int vv1 = edge.v1();
            const btm::math::dvec3& v0 = vertices[vv0].position;
            const btm::math::dvec3& v1 = vertices[vv1].position;
            total_edge_length += (v1 - v0).length();
        }
        m_average_edge_length = total_edge_length / static_cast<double>(edges.size());
    }

    btm::geometry::AABB MeshExplicit::getBoundingBox() {
        if (vertices.size() == 0) {
            return btm::geometry::AABB(); // empty bounding box
        }
        double min_x = std::numeric_limits<double>::max();
        double min_y = std::numeric_limits<double>::max();
        double min_z = std::numeric_limits<double>::max();
        double max_x = std::numeric_limits<double>::lowest();
        double max_y = std::numeric_limits<double>::lowest();
        double max_z = std::numeric_limits<double>::lowest();

        for (const auto& v_pair : vertices) {
            const btm::math::dvec3& coords = v_pair.position;
            if (coords.x() < min_x)
                min_x = coords.x();
            if (coords.y() < min_y)
                min_y = coords.y();
            if (coords.z() < min_z)
                min_z = coords.z();
            if (coords.x() > max_x)
                max_x = coords.x();
            if (coords.y() > max_y)
                max_y = coords.y();
            if (coords.z() > max_z)
                max_z = coords.z();
        }
        btm::geometry::AABB bbox({ min_x, min_y, min_z }, { max_x, max_y, max_z });
        return bbox;
    }

    void MeshExplicit::translate(const btm::math::dvec3& offset) {
        for (auto& vert : vertices) {
            btm::math::dvec3& coords = vert.position;
            coords = coords + offset;
        }
        for (auto& face : faces) {
            face.translate(offset);
        }
    }

    void MeshExplicit::flip_all_faces() {
        for (auto& face : faces) {
            face.flip();
        }
        // curvatures are invalidated by flipping the faces, so we clear them to force recomputation
        // Recompute face normals after flipping
        calculate_face_normals();
        calculate_vertex_normals();
    }

    void MeshExplicit::build_adjacency() {
        vertex_adjacency.clear();
        vertex_adjacency.resize(vertices.size());

        face_adjacency.clear();
        face_adjacency.resize(faces.size());

        size_t num_faces = faces.size();
        for (_UINT32 f = 0; f < num_faces; ++f) {
            const auto& face = faces[f];
            _UINT32 vs[3] = { face.v0, face.v1, face.v2 };
            for (int i = 0; i < 3; ++i) {
                auto v = vs[i];
                auto vn = vs[(i + 1) % 3];

                VertexAdjacency& va1 = vertex_adjacency[v];
                VertexAdjacency& va2 = vertex_adjacency[vn];

                va1.incident_faces.push_back(f);
                va1.neighbor_vertices.push_back(vn);
                va2.incident_faces.push_back(f);
                va2.neighbor_vertices.push_back(v);
            }

            adjacent_faces(f, face_adjacency[f]);
        }
        // now remove duplicate neighbor vertices and faces for each vertex
        for (auto& va : vertex_adjacency) {
            std::sort(va.neighbor_vertices.begin(), va.neighbor_vertices.end());
            va.neighbor_vertices.erase(std::unique(va.neighbor_vertices.begin(), va.neighbor_vertices.end()), va.neighbor_vertices.end());

            std::sort(va.incident_faces.begin(), va.incident_faces.end());
            va.incident_faces.erase(std::unique(va.incident_faces.begin(), va.incident_faces.end()), va.incident_faces.end());
        }
    }

    void MeshExplicit::calculate_corner_angles() {
        for (auto& face : faces) {
            const auto& v0 = vertices[face.v0].position;
            const auto& v1 = vertices[face.v1].position;
            const auto& v2 = vertices[face.v2].position;
            face.angles[0] = btm::geometry::corner_angle(v0, v1, v2);
            face.angles[1] = btm::geometry::corner_angle(v1, v2, v0);
            face.angles[2] = btm::geometry::corner_angle(v2, v0, v1);
        }
    }

    void MeshExplicit::calculate_edges_attributes() {
        for (const auto& edge_pair : edges) {
            const EdgeExplicit& edge = edge_pair.second;
            if (edge.is_boundary()) {
                vertices[edge.v0()].is_boundary = true;
                vertices[edge.v1()].is_boundary = true;
            }
        }
    }

    void MeshExplicit::build_attributes() {
        orient();
        calculate_face_attributes();  // compute face normals, centers, and areas
        calculate_edges_attributes(); // compute boundary flags for vertices based on edges
        calculate_corner_angles();    // compute corner angles for each face
        compute_vertex_attributes();  // compute vertex normals based on face normals and corner angles
        compute_voronoi_areas();      // compute Voronoi areas for each vertex
    }

    void MeshExplicit::clear_faces_status() {
        // visited_faces.clear();
        // visited_faces.reserve(faces.size());
        visited_faces.assign(faces.size(), false);
    }

    void MeshExplicit::orient()
    {
        int face_count = faces.size();
        if (face_count == 0) return; // empty mesh, nothing to orient
        clear_faces_status();

        int seed = 0; // start from the first face
        visited_faces[0] = true;
        std::queue<int> Q;
        Q.push(seed);
        int count = 1;
        while (!Q.empty()) {
            int f = Q.front(); Q.pop();

            FaceExplicit& face = faces[f];
            int nvF = 3; // Since it's a triangle

            for (int e = 0; e < nvF; e++) {
                int a = face.v(e);
                int b = face.v((e + 1) % nvF);

                edge_key key = make_edge_key(a, b);
                auto* edge = find_edge(key);
                if (!edge) continue; // edge not found, skip

                for (auto& face_id : edge->incident_faces) {
                    if (face_id == f) continue; // skip the current face
                    if (face_id == (_UINT32)-1) continue; // invalid face index, skip
                    FaceExplicit& adj_face = faces[face_id];
                    if (visited_faces[face_id]) continue; // already visited
                    int nvG = 3; // Since it's a triangle

                    bool same_dir = false;
                    for (int k = 0; k < nvG; k++) {
                        int c = adj_face.v(k);
                        int d = adj_face.v((k + 1) % nvG);
                        if (c == a && d == b) {
                            same_dir = true;
                            break;
                        }
                    }
                    if (same_dir)
                    {
                        adj_face.flip(); // flip the adjacent face to maintain consistent orientation
                    }

                    visited_faces[face_id] = true;
                    Q.push(face_id);
                    ++count;
                }
            }
        }
    }
    double MeshExplicit::component_signed_volume() {
        double vol = 0.0;
        for (FaceExplicit& face : faces) {
            int nv = 3; // triangles only

            auto tri_vol = [&](int i0, int i1, int i2) {
                btm::math::dvec3 a = vertices[i0].position;
                btm::math::dvec3 b = vertices[i1].position;
                btm::math::dvec3 c = vertices[i2].position;

                return btm::geometry::signedVolume(btm::geometry::Triangle{ a, b, c });
                };

            vol += tri_vol(face.v0, face.v1, face.v2);
        }

        return vol;
    }
} // namespace btm