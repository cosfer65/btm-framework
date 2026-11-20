#pragma once

#include "vector.h"
#include "barycentric.h"

namespace btm::geometry {

    struct Tetrahedron {
        btm::math::dpoint3 a;
        btm::math::dpoint3 b;
        btm::math::dpoint3 c;
        btm::math::dpoint3 d;
    };

    // -----------------------------------------------------------------------------
    // Signed volume (6x actual volume)
    // -----------------------------------------------------------------------------
    inline double signedVolume6(const Tetrahedron& t) {
        btm::math::dvec3 ad = t.a - t.d;
        btm::math::dvec3 bd = t.b - t.d;
        btm::math::dvec3 cd = t.c - t.d;
        return btm::math::dot(ad, cross(bd, cd));
    }

    // -----------------------------------------------------------------------------
    // Actual volume
    // -----------------------------------------------------------------------------
    inline double volume(const Tetrahedron& t) {
        return std::fabs(signedVolume6(t)) / 6.0;
    }

    // -----------------------------------------------------------------------------
    // Orientation: positive if ABCD is positively oriented
    // -----------------------------------------------------------------------------
    inline double orient3D(const Tetrahedron& t) {
        return signedVolume6(t);
    }

    // -----------------------------------------------------------------------------
    // Barycentric coordinates inside a tetrahedron
    // -----------------------------------------------------------------------------
    struct Barycentric4 {
        double w0; // weight for a
        double w1; // weight for b
        double w2; // weight for c
        double w3; // weight for d
    };

    inline Barycentric4 barycentric(const Tetrahedron& t, const btm::math::dpoint3& p) {
        double v6 = signedVolume6(t);
        if (v6 == 0) {
            return Barycentric4{ 0,0,0,0 };
        }

        Tetrahedron t0{ p, t.b, t.c, t.d };
        Tetrahedron t1{ t.a, p, t.c, t.d };
        Tetrahedron t2{ t.a, t.b, p, t.d };
        Tetrahedron t3{ t.a, t.b, t.c, p };

        double w0 = signedVolume6(t0) / v6;
        double w1 = signedVolume6(t1) / v6;
        double w2 = signedVolume6(t2) / v6;
        double w3 = signedVolume6(t3) / v6;

        return Barycentric4{ w0, w1, w2, w3 };
    }

    // -----------------------------------------------------------------------------
    // Point-in-tetrahedron test
    // -----------------------------------------------------------------------------
    inline bool containsPoint(const Tetrahedron& t, const btm::math::dpoint3& p) {
        Barycentric4 bc = barycentric(t, p);

        return bc.w0 >= 0.0 && bc.w1 >= 0.0 &&
            bc.w2 >= 0.0 && bc.w3 >= 0.0 &&
            bc.w0 <= 1.0 && bc.w1 <= 1.0 &&
            bc.w2 <= 1.0 && bc.w3 <= 1.0;
    }

    // -----------------------------------------------------------------------------
    // Closest point on tetrahedron (useful for FEM, SDF, collision)
    // -----------------------------------------------------------------------------
    inline btm::math::dpoint3 closestPoint(const Tetrahedron& t, const btm::math::dpoint3& p) {
        // Compute barycentric coordinates
        Barycentric4 bc = barycentric(t, p);

        // If inside, return p projected into tetrahedron
        if (containsPoint(t, p)) {
            return p;
        }

        // Otherwise, clamp barycentric coordinates to the simplex
        double w0 = std::max(double(0), bc.w0);
        double w1 = std::max(double(0), bc.w1);
        double w2 = std::max(double(0), bc.w2);
        double w3 = std::max(double(0), bc.w3);

        double sum = w0 + w1 + w2 + w3;
        if (sum == double(0)) {
            // Degenerate tetrahedron: return closest vertex
            double da = btm::math::distanceSquared(p, t.a);
            double db = btm::math::distanceSquared(p, t.b);
            double dc = btm::math::distanceSquared(p, t.c);
            double dd = btm::math::distanceSquared(p, t.d);

            double m = std::min({ da, db, dc, dd });
            if (m == da) return t.a;
            if (m == db) return t.b;
            if (m == dc) return t.c;
            return t.d;
        }

        w0 /= sum;
        w1 /= sum;
        w2 /= sum;
        w3 /= sum;

        return btm::math::dpoint3{
            t.a.x() * w0 + t.b.x() * w1 + t.c.x() * w2 + t.d.x() * w3,
            t.a.y() * w0 + t.b.y() * w1 + t.c.y() * w2 + t.d.y() * w3,
            t.a.z() * w0 + t.b.z() * w1 + t.c.z() * w2 + t.d.z() * w3
        };
    }

} // namespace btm
