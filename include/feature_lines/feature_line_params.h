#pragma once

namespace btm::feature_lines
{
    struct FeatureLineParameters
    {
        // --- Curvature-based feature lines ---
        double ridge_threshold = 0.05;   // |k1| > threshold
        double valley_threshold = 0.05;   // |k1| > threshold

        // Minimum length (in number of vertices) to keep a line
        int minLineSize = 3;

        // Maximum number of steps when tracing a ridge/valley
        int maxTraceSteps = 200;

        // --- Dihedral-based creases ---
        double dihedralAngleThreshold = 35.0;  // degrees

        // Optional smoothing of traced lines
        bool smoothLines = false;
        int  smoothingIterations = 3;
    };
}
