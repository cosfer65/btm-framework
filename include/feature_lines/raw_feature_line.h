#pragma once

#include <vector>

#include "feature_types.h"

namespace btm::feature_lines
{
    struct RawFeatureLine
    {
        FeatureType type = FeatureType::Unknown;

        //------------------------------------------------------------------
        // Ordered polyline vertices from traceCurvatureLine()
        //------------------------------------------------------------------

        std::vector<std::size_t> vertexIndices;

        //------------------------------------------------------------------
        // Detection confidence / curvature strength
        //------------------------------------------------------------------

        double strength = 0.0;

        //------------------------------------------------------------------
        // Optional metadata
        //------------------------------------------------------------------

        double maxCurvature = 0.0;
        double meanCurvature = 0.0;

        //------------------------------------------------------------------
        // Geometry
        //------------------------------------------------------------------
        double length = 0.0;

        //------------------------------------------------------------------
        // Part II feature line consolidation metrics
        //------------------------------------------------------------------
        double salience = 0.0;
        double meanCurvatureContrast = 0.0;
        double curvatureVariance = 0.0;


        bool empty() const {
            return vertexIndices.empty();
        }
    };
}