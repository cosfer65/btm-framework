#pragma once

#include "vector.h"

// Plane structure and related functions

namespace btm::geometry {
    struct Plane {
        btm::math::dvec3  normal; // assumed normalized
        double d{ 0.0f }; // ax + by + cz + d = 0

        Plane() = default;

        Plane(const btm::math::dvec3& n, double dd) : normal(n), d(dd) {}

        static Plane fromPointNormal(const btm::math::dpoint3& p, const btm::math::dvec3& n) {
            btm::math::dvec3 nn = normalize(n);
            double dd = -dot(nn, p - btm::math::dpoint3{ 0.0f, 0.0f, 0.0f });
            return Plane{ nn, dd };
        }
    };

    inline double signedDistance(const Plane& plane, const btm::math::dpoint3& p) {
        return dot(plane.normal, p - btm::math::dpoint3{ 0.0f, 0.0f, 0.0f }) + plane.d;
    }

    inline btm::math::dpoint3 project(const Plane& plane, const btm::math::dpoint3& p) {
        double dist = signedDistance(plane, p);
        return p - plane.normal * dist;
    }

    inline bool isAbove(const Plane& plane, const btm::math::dpoint3& p) {
        return signedDistance(plane, p) > 0.0f;
    }

    inline bool isBelow(const Plane& plane, const btm::math::dpoint3& p) {
        return signedDistance(plane, p) < 0.0f;
    }
} // namespace btm
