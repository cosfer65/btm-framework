#pragma once

#include "vector.h"

// Geometric orientation tests

namespace btm::geometry {
    // 2D orientation using x,y components
    inline double orient2D(const btm::math::dpoint3& a, const btm::math::dpoint3& b, const btm::math::dpoint3& c) {
        double ax = a.x(), ay = a.y();
        double bx = b.x(), by = b.y();
        double cx = c.x(), cy = c.y();
        return (bx - ax) * (cy - ay) - (by - ay) * (cx - ax);
    }

    // 3D orientation (signed volume * 6)
    inline double orient3D(const btm::math::dpoint3& a,
        const btm::math::dpoint3& b,
        const btm::math::dpoint3& c,
        const btm::math::dpoint3& d)
    {
        btm::math::dvec3 ad = a - d;
        btm::math::dvec3 bd = b - d;
        btm::math::dvec3 cd = c - d;
        return dot(ad, cross(bd, cd));
    }

} // namespace btm
