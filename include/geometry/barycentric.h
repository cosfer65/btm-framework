#pragma once

#include "vector.h"

// Barycentric coordinates structure and related functions

namespace btm::geometry {
    struct barycentric_t {
        double u{ 0 };
        double v{ 0 };
        double w{ 0 };
    };

    inline barycentric_t barycentric(const btm::math::dpoint3& p,
        const btm::math::dpoint3& a, const btm::math::dpoint3& b, const btm::math::dpoint3& c)
    {
        btm::math::dvec3 v0 = b - a;
        btm::math::dvec3 v1 = c - a;
        btm::math::dvec3 v2 = p - a;

        double d00 = btm::math::dot(v0, v0);
        double d01 = btm::math::dot(v0, v1);
        double d11 = btm::math::dot(v1, v1);
        double d20 = btm::math::dot(v2, v0);
        double d21 = btm::math::dot(v2, v1);

        double denom = d00 * d11 - d01 * d01;
        if (denom == 0) {
            return barycentric_t{ 0, 0, 0 };
        }

        double v = (d11 * d20 - d01 * d21) / denom;
        double w = (d00 * d21 - d01 * d20) / denom;
        double u = 1 - v - w;

        return barycentric_t{ u, v, w };
    }

    inline bool isInsideTriangle(const barycentric_t& b) {
        return b.u >= 0 && b.v >= 0 && b.w >= 0 &&
            b.u <= 1 && b.v <= 1 && b.w <= 1;
    }
} // namespace btm
