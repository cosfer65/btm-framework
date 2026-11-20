#pragma once

#include "vector.h"

// Line, ray, and segment structures and related functions

namespace btm::geometry {
    struct line {
        btm::math::dpoint3 origin;
        btm::math::dvec3   direction; // not necessarily normalized
    };

    inline btm::math::dpoint3 evaluate(const line& l, float t) {
        return l.origin + l.direction * t;
    }

    struct ray {
        btm::math::dpoint3 origin;
        btm::math::dvec3   direction; // assumed normalized for many uses
    };

    inline btm::math::dpoint3 evaluate(const ray& r, float t) {
        return r.origin + r.direction * t;
    }

    struct segment {
        btm::math::dpoint3 a;
        btm::math::dpoint3 b;
    };

    inline btm::math::dpoint3 evaluate(const segment& s, float t) {
        // t in [0,1]
        btm::math::dvec3 ab = s.b - s.a;
        return s.a + ab * t;
    }
}
