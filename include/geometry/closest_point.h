#pragma once

#include "vector.h"
#include "line.h"
#include "triangle.h"
#include "barycentric.h"

// Closest point and distance functions for segments and triangles
namespace btm::geometry {

    inline btm::math::dpoint3 closestPoint(const segment& s, const btm::math::dpoint3& p) {
        btm::math:: dvec3 ab = s.b - s.a;
        double abLenSq = ab.length_sq();
        if (abLenSq == 0.0f) {
            return s.a;
        }
        double t = btm::math::dot(p - s.a, ab) / abLenSq;
        if (t < 0.0f) t = 0.0f;
        if (t > 1.0f) t = 1.0f;
        return evaluate(s, t);
    }

    inline double distanceSquared(const btm::math::dpoint3& o, const btm::math::dpoint3& p) {
        btm::math::dvec3 diff = o - p;
        return diff.length_sq();
    }

    inline double distanceSquared(const segment& s, const btm::math::dpoint3& p) {
        btm::math::dpoint3 cp = closestPoint(s, p);
        return distanceSquared(cp, p);
    }

    inline btm::math::dpoint3 closestPoint(const Triangle& tri, const btm::math::dpoint3& p) {
        // Ericson-style triangle closest point
        btm::math::dvec3 ab = tri.b - tri.a;
        btm::math::dvec3 ac = tri.c - tri.a;
        btm::math::dvec3 ap = p - tri.a;

        double d1 = btm::math::dot(ab, ap);
        double d2 = btm::math::dot(ac, ap);
        if (d1 <= 0.0f && d2 <= 0.0f) return tri.a;

        btm::math::dvec3 bp = p - tri.b;
        double d3 = btm::math::dot(ab, bp);
        double d4 = btm::math::dot(ac, bp);
        if (d3 >= 0.0f && d4 <= d3) return tri.b;

        double vc = d1 * d4 - d3 * d2;
        if (vc <= 0.0f && d1 >= 0.0f && d3 <= 0.0f) {
            double v = d1 / (d1 - d3);
            return tri.a + ab * v;
        }

        btm::math::dvec3 cp = p - tri.c;
        double d5 = btm::math::dot(ab, cp);
        double d6 = btm::math::dot(ac, cp);
        if (d6 >= 0.0f && d5 <= d6) return tri.c;

        double vb = d5 * d2 - d1 * d6;
        if (vb <= 0.0f && d2 >= 0.0f && d6 <= 0.0f) {
            double w = d2 / (d2 - d6);
            return tri.a + ac * w;
        }

        double va = d3 * d6 - d5 * d4;
        if (va <= 0.0f && (d4 - d3) >= 0.0f && (d5 - d6) >= 0.0f) {
            double w = (d4 - d3) / ((d4 - d3) + (d5 - d6));
            return tri.b + (tri.c - tri.b) * w;
        }

        // Inside face region
        barycentric_t bc = barycentric(tri, p);
        return btm::math::dpoint3{
            tri.a.x()* bc.u + tri.b.x() * bc.v + tri.c.x() * bc.w,
                tri.a.y()* bc.u + tri.b.y() * bc.v + tri.c.y() * bc.w,
                tri.a.z()* bc.u + tri.b.z() * bc.v + tri.c.z() * bc.w
        };
    }

    inline double distanceSquared(const Triangle& tri, const btm::math::dpoint3& p) {
        btm::math::dpoint3 cp = closestPoint(tri, p);
        return distanceSquared(cp, p);
    }

    inline float length(const segment& s) {
        return distance(s.a, s.b);
    }

    inline float lengthSquared(const segment& s) {
        return distanceSquared(s.a, s.b);
    }
} // namespace btm
