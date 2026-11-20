#pragma once
#include <vector>
#include "raw_feature_line.h"
#include "feature_line_salience.h"

namespace btm::mesh {
    class IMeshSource;
}

namespace btm::feature_lines
{
    struct ConsolidationParameters
    {
        double maxDirectionAngleDegrees = 10.0;
        double maxCentroidDistance      = 2.0;   // in units of avg triangle size
        FeatureLineSalience salience;
    };

    std::vector<std::size_t> consolidate_feature_lines(
        const std::vector<RawFeatureLine>& lines,
        const ConsolidationParameters& params,
        const btm::mesh::IMeshSource& mesh);
}
