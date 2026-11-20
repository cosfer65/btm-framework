#pragma once

namespace btm::feature_lines
{
    struct FeatureLineSalience
    {
        double lengthWeight            = 1.0;
        double curvatureContrastWeight = 1.0;
        double curvatureVarianceWeight = 0.5;

        double minScore                = 0.3; // threshold for “significant” lines
    };
}
