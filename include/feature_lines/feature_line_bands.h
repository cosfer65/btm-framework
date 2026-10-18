#pragma once
#include <vector>
#include "feature_line.h"

namespace btm
{
    struct FeatureLineBand
    {
        std::vector<std::size_t> lineIndices; // indices into global FeatureLine array
        // optional: band centroid, dominant direction, etc.
        // storing centroids and directions for each band could speed further processing
    };
}
