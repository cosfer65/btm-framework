#pragma once

#include "raw_feature_line.h"
#include "curvature_definitions.h"
#include "feature_line_params.h"

namespace btm::mesh {
    class IMeshSource;
}

namespace btm::feature_lines
{  
    class FeatureLineExtractor
    {
    private:
        const btm::mesh::IMeshSource& m_mesh;
        const btm::curvature::CurvatureField& m_curvature;
        FeatureLineParameters  m_params;
        int num_vertices;
    public:
        FeatureLineExtractor(const btm::mesh::IMeshSource& mesh, const btm::curvature::CurvatureField& curvature, const FeatureLineParameters& params);

        // --- Public API ---------------------------------------------------------

        // Extract only ridge lines
        std::vector<RawFeatureLine> extractRidges();

        // Extract only valley lines
        std::vector<RawFeatureLine> extractValleys();

        // Extract sharp creases (dihedral-angle based)
        std::vector<RawFeatureLine> extractCreases();

        // Extract everything
        std::vector<RawFeatureLine> extractAll();

    private:
        // --- Internal helpers ---------------------------------------------------

        // Ridge/valley tracing from a seed vertex
        RawFeatureLine traceCurvatureLine(int seedVertex, bool ridge);

        // Check if vertex satisfies ridge/valley criteria
        bool isRidgeVertex(int v) const;
        bool isValleyVertex(int v) const;

        // Compute dihedral angle for an edge
        double computeDihedralAngle(int edgeIndex) const;

        // Build crease lines from marked edges
        std::vector<RawFeatureLine> buildCreaseLines(const std::vector<int>& creaseEdges);
    };
}