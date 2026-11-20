#pragma once

#include <cmath>

namespace btm::math {
    void eigenSymmetric2x2(double a, double b, double c,
                            double& l1, double& l2,
                            double& v1x, double& v1y,
                            double& v2x, double& v2y)
    {
        // trace and determinant
        double tr = a + c;
        double det = a * c - b * b;
        double disc = tr * tr - 4.0 * det;
        if (disc < 0.0) disc = 0.0;
        double s = std::sqrt(disc);

        l1 = 0.5 * (tr + s);
        l2 = 0.5 * (tr - s);

        // eigenvector for l1
        if (std::fabs(b) > 1e-12) {
            v1x = l1 - c;
            v1y = b;
        }
        else {
            // matrix is diagonal or nearly
            v1x = 1.0;
            v1y = 0.0;
        }
        double n1 = std::sqrt(v1x * v1x + v1y * v1y);
        if (n1 > 0.0) { v1x /= n1; v1y /= n1; }

        // eigenvector for l2: orthogonal to v1
        v2x = -v1y;
        v2y = v1x;
    }
}