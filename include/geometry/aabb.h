#pragma once

#include "vector.h"

// Axis-Aligned Bounding Box (AABB) structure and related functions

namespace btm::geometry {
    struct AABB {
        btm::math::dpoint3 min_p;
        btm::math::dpoint3 max_p;

        AABB()
            : min_p{ 0.0f, 0.0f, 0.0f }
            , max_p{ 0.0f, 0.0f, 0.0f }
        {}

        AABB(const btm::math::dpoint3& mi, const btm::math::dpoint3& ma)
            : min_p(mi), max_p(ma)
        {}
    };

    inline AABB merge(const AABB& a, const AABB& b) {
        btm::math::dpoint3 mi{
            std::min(a.min_p.x(), b.min_p.x()),
            std::min(a.min_p.y(), b.min_p.y()),
            std::min(a.min_p.z(), b.min_p.z())
        };
        btm::math::dpoint3 ma{
            std::max(a.max_p.x(), b.max_p.x()),
            std::max(a.max_p.y(), b.max_p.y()),
            std::max(a.max_p.z(), b.max_p.z())
        };
        return AABB{ mi, ma };
    }

    inline bool intersects(const AABB& a, const AABB& b) {
        if (a.max_p.x() < b.min_p.x() || a.min_p.x() > b.max_p.x()) return false;
        if (a.max_p.y() < b.min_p.y() || a.min_p.y() > b.max_p.y()) return false;
        if (a.max_p.z() < b.min_p.z() || a.min_p.z() > b.max_p.z()) return false;
        return true;
    }

    inline void expand(AABB& box, double amount) {
        box.min_p.x() -= amount;
        box.min_p.y() -= amount;
        box.min_p.z() -= amount;
        box.max_p.x() += amount;
        box.max_p.y() += amount;
        box.max_p.z() += amount;
    }

    inline double surfaceArea(const AABB& box) {
        btm::math::dvec3 extents{
            box.max_p.x() - box.min_p.x(),
            box.max_p.y() - box.min_p.y(),
            box.max_p.z() - box.min_p.z()
        };
        return 2.0f * (extents.x() * extents.y() +
            extents.x() * extents.z() +
            extents.y() * extents.z());
    }

    inline btm::math::dpoint3 center(const AABB& box) {
        return btm::math::dpoint3{
            0.5f * (box.min_p.x() + box.max_p.x()),
                0.5f * (box.min_p.y() + box.max_p.y()),
                0.5f * (box.min_p.z() + box.max_p.z())
        };
    }
} // namespace btm
