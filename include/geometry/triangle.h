#pragma once

#include "vector.h"
#include "barycentric.h"
#include "geometry.h"

// Triangle structure and related functions

namespace btm::geometry {
    struct Triangle {
        btm::math::dpoint3 a;
        btm::math::dpoint3 b;
        btm::math::dpoint3 c;
    };

    inline btm::math::dvec3 normal(const Triangle& tri) {
        return calc_normal(tri.a, tri.b, tri.c);
    }

    inline double area(const Triangle& tri) {
        return triangle_area(tri.b - tri.a, tri.c - tri.b, tri.a - tri.c);
    }

    inline barycentric_t barycentric(const Triangle& tri, const btm::math::dpoint3& p) {
        return barycentric(p, tri.a, tri.b, tri.c);
    }

    inline bool pointInTriangle(const btm::math::dpoint3& p,
        const btm::math::dpoint3& a,
        const btm::math::dpoint3& b,
        const btm::math::dpoint3& c)
    {
        barycentric_t bc = barycentric(p, a, b, c);
        return isInsideTriangle(bc);
    }

    inline bool containsPoint(const Triangle& tri, const btm::math::dpoint3& p) {
        return pointInTriangle(p, tri.a, tri.b, tri.c);
    }

    // Simple triangle-triangle intersection (not fully robust)
    inline bool triangleTriangleIntersect(const Triangle& t0, const Triangle& t1)
    {
        // Very minimal: check if any vertex of t0 is inside t1 and vice versa.
        if (containsPoint(t1, t0.a) ||
            containsPoint(t1, t0.b) ||
            containsPoint(t1, t0.c)) {
            return true;
        }
        if (containsPoint(t0, t1.a) ||
            containsPoint(t0, t1.b) ||
            containsPoint(t0, t1.c)) {
            return true;
        }
        // For Phase 1, this is enough; later we can add full segment-triangle tests.
        return false;
    }

    inline double signedVolume(const Triangle& tri) {
        return (tri.a.dot(tri.b.cross(tri.c))) / 6.0;
    }
} // namespace btm
