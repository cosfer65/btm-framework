#pragma once
#include <vector>
#include "vector.h"

namespace btm{
    template<typename T>
    struct FeatureLine
    {
        std::vector<int> vertices;              // Ordered list of vertex indices forming the polyline
        // std::vector<std::size_t> edgeIndices;   // indices into global FeatureEdge array

        // explicit 3D points (do not go into the mesh, it is not cache frienly)
        std::vector<basepoint3<T>> points;

        // cached geometric properties
        T length = 0.0;
        T meanCurvatureContrast = 0.0;
        T curvatureVariance = 0.0;

        // direction + centroid for clustering
        // e.g. 3D vector + point
        // dvec3 direction;
        // dvec3 centroid;

        // Convenience: clear both containers
        void clear()
        {
            vertices.clear();
            // edgeIndices.clear();
            points.clear();
        }

        bool empty() const { return vertices.empty(); }
    };
}
