#pragma once
#include <vector>
#include "feature_line.h"
#include "feature_line_bands.h"
#include "feature_line_salience.h"
#include "feature_edge.h"

#include "mesh_explicit.h"

namespace btm
{
    struct ConsolidationParameters
    {
        double maxDirectionAngleDegrees = 10.0;
        double maxCentroidDistance      = 2.0;   // in units of avg triangle size
        FeatureLineSalience salience;
    };

    // Step 1: cluster lines into bands
    // std::vector<FeatureLineBand> clusterFeatureLines(
    //     const std::vector<FeatureLine<double>>& lines,
    //     const ConsolidationParameters& params,
    //     const MeshExplicit<double>& mesh);
    // 
    // // Step 2: select representative lines per band
    // std::vector<std::size_t> selectRepresentativeLines(
    //     const std::vector<FeatureLine<double>>& lines,
    //     const std::vector<FeatureLineBand>& bands,
    //     const ConsolidationParameters& params);

    // Step 3: convert representatives back to FeatureEdges for segmentation
    // std::vector<FeatureEdge> buildConsolidatedFeatureEdges(
    //     const std::vector<FeatureLine<double>>& lines,
    // 
    
    std::vector<std::size_t> consolidate_feature_lines(
        const std::vector<FeatureLine<double>>& lines,
        const ConsolidationParameters& params,
        const MeshExplicit<double>& mesh);
}
