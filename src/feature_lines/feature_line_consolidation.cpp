#include "feature_line_consolidation.h"
#include <algorithm>
#include <cmath>

#include "vector.h"
//#include "mesh_explicit.h"

namespace btm
{

    // ------------------------------------------------------------
    // Utility: compute centroid of polyline vertices
    // ------------------------------------------------------------
    static dvec3 computeCentroid(const FeatureLine<double>& line, const MeshExplicit<double>& mesh)
    {
        dvec3 c{0,0,0};
        if (line.vertices.empty()) return c;

        for (std::size_t vid : line.vertices)
            c += mesh.vertices[vid].position;

        return c / double(line.vertices.size());
    }

    // ------------------------------------------------------------
    // Utility: compute principal direction of polyline
    // (simple: direction from first to last vertex)
    // ------------------------------------------------------------
    static dvec3 computeDirection(const FeatureLine<double>& line, const MeshExplicit<double>& mesh)
    {
        if (line.vertices.size() < 2)
            return dvec3{0,0,0};

        dvec3 p0 = mesh.vertices[line.vertices.front()].position;
        dvec3 p1 = mesh.vertices[line.vertices.back()].position;
        return normalize(p1 - p0);
    }

    // ------------------------------------------------------------
    // clusterFeatureLines:
    // Group parallel lines into bands based on:
    //   - direction similarity
    //   - centroid proximity
    // ------------------------------------------------------------
    std::vector<FeatureLineBand> clusterFeatureLines(
        const std::vector<FeatureLine<double>>& lines,
        const ConsolidationParameters& params,
        const MeshExplicit<double>& mesh)
    {
        const std::size_t N = lines.size();
        std::vector<dvec3> centroids(N);
        std::vector<dvec3> directions(N);

        // Precompute geometric properties
        for (std::size_t i = 0; i < N; ++i)
        {
            centroids[i]  = computeCentroid(lines[i], mesh);
            directions[i] = computeDirection(lines[i], mesh);
        }

        // Band assignment
        std::vector<bool> visited(N, false);
        std::vector<FeatureLineBand> bands;

        for (std::size_t i = 0; i < N; ++i)
        {
            if (visited[i]) continue;

            FeatureLineBand band;
            std::queue<std::size_t> q;

            q.push(i);
            visited[i] = true;

            while (!q.empty())
            {
                std::size_t a = q.front();
                q.pop();

                band.lineIndices.push_back(a);

                for (std::size_t b = 0; b < N; ++b)
                {
                    if (visited[b]) continue;

                    // Direction similarity
                    double ang = vector_angle<double>(directions[a], directions[b]);
                    if (ang > params.maxDirectionAngleDegrees)
                        continue;

                    // Centroid proximity
                    dvec3 diff = centroids[a] - centroids[b];
                    double dist = diff.length();
                    if (dist > params.maxCentroidDistance)
                        continue;

                    // Same band
                    visited[b] = true;
                    q.push(b);
                }
            }

            bands.push_back(band);
        }

        return bands;
    }


    // ------------------------------------------------------------
    // Utility: normalize a vector of values to [0, 1]
    // ------------------------------------------------------------
    static std::vector<double> normalizeScores(const std::vector<double>& values)
    {
        std::vector<double> out(values.size(), 0.0);
        if (values.empty()) return out;

        double minV = values[0];
        double maxV = values[0];

        for (double v : values)
        {
            minV = std::min(minV, v);
            maxV = std::max(maxV, v);
        }

        double range = maxV - minV;
        if (range < 1e-12)
        {
            // all equal → set to 1.0
            std::fill(out.begin(), out.end(), 1.0);
            return out;
        }

        for (std::size_t i = 0; i < values.size(); ++i)
            out[i] = (values[i] - minV) / range;

        return out;
    }

    // ------------------------------------------------------------
    // Compute salience scores for all lines
    // ------------------------------------------------------------
    static std::vector<double> computeLineScores(
        const std::vector<FeatureLine<double>>& lines,
        const FeatureLineSalience& params)
    {
        const std::size_t N = lines.size();
        std::vector<double> lengths(N, 0.0);
        std::vector<double> contrasts(N, 0.0);
        std::vector<double> variances(N, 0.0);

        for (std::size_t i = 0; i < N; ++i)
        {
            lengths[i] = lines[i].length;
            contrasts[i] = lines[i].meanCurvatureContrast;
            variances[i] = lines[i].curvatureVariance;
        }

        auto nL = normalizeScores(lengths);
        auto nC = normalizeScores(contrasts);
        auto nV = normalizeScores(variances);

        std::vector<double> scores(N, 0.0);

        for (std::size_t i = 0; i < N; ++i)
        {
            // Higher length, higher contrast, lower variance → higher score
            scores[i] =
                params.lengthWeight * nL[i] +
                params.curvatureContrastWeight * nC[i] -
                params.curvatureVarianceWeight * nV[i];
        }

        return scores;
    }

    // ------------------------------------------------------------
    // Select one representative line per band
    // ------------------------------------------------------------
    std::vector<std::size_t> selectRepresentativeLines(
        const std::vector<FeatureLine<double>>& lines,
        const std::vector<FeatureLineBand>& bands,
        const ConsolidationParameters& params)
    {
        std::vector<std::size_t> representatives;
        if (lines.empty() || bands.empty())
            return representatives;

        // Precompute scores
        auto scores = computeLineScores(lines, params.salience);

        for (const auto& band : bands)
        {
            if (band.lineIndices.empty())
                continue;

            double bestScore = -1e30;
            std::size_t bestIndex = band.lineIndices.front();

            for (std::size_t idx : band.lineIndices)
            {
                if (idx >= scores.size())
                    continue;

                double s = scores[idx];
                if (s > bestScore)
                {
                    bestScore = s;
                    bestIndex = idx;
                }
            }

            // Apply global minimum salience threshold
            if (bestScore >= params.salience.minScore)
                representatives.push_back(bestIndex);
        }

        return representatives;
    }


    std::vector<std::size_t> consolidate_feature_lines(
        const std::vector<FeatureLine<double>>& lines,
        const ConsolidationParameters& params,
        const MeshExplicit<double>& mesh)
    {
        std::vector<std::size_t> representatives;

        // STEP 1: Cluster lines into bands
        auto bands = clusterFeatureLines(lines, params, mesh);

        // STEP 2: Select one representative line per band
        representatives = selectRepresentativeLines(lines, bands, params);

        return representatives;
    }

}
