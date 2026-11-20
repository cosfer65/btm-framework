#pragma once
#include <vector>

namespace btm::feature_lines
{
    struct FeatureLineBand
    {
        std::vector<std::size_t> lineIndices;
        double averageSalience = 0.0;
    };
}
