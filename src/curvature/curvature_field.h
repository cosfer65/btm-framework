#pragma once

#include <vector>

#include "vector.h"

#include "curvature_definitions.h"

namespace btm::mesh {
    class IMeshSource;
}

namespace btm::curvature
{
    void orient_field(const btm::mesh::IMeshSource& mesh, std::vector<btm::math::dvec3>& dir1, std::vector<btm::math::dvec3>& dir2,
        const std::vector<double>& k1, const std::vector<double>& k2, double anisotropyThreshold = 1e-6);

    void orient_field(const btm::mesh::IMeshSource& mesh, CurvatureField& curvatures, double anisotropyThreshold = 1e-6);
    
}
