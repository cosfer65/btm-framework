#pragma once

#include "tetrahedron.h"
#include "vector.h"

namespace btm::geometry {

    // N_i(p) = barycentric weight w_i
    inline Barycentric4 shapeFunctions(const Tetrahedron& t, const btm::math::dpoint3& p) {
        return barycentric(t, p);
    }

    // Gradients of shape functions (constant per element)
    struct ShapeFunctionGradients {
        btm::math::dvec3 gradN0;
        btm::math::dvec3 gradN1;
        btm::math::dvec3 gradN2;
        btm::math::dvec3 gradN3;
    };

    inline ShapeFunctionGradients shapeFunctionGradients(const Tetrahedron& t) {
        // Using formula: grad N_i = (1 / (6V)) * n_i
        // where n_i is normal of opposite face with proper sign.
        double v6 = signedVolume6(t);
        if (v6 == 0) {
            return ShapeFunctionGradients{
                btm::math::dvec3{0,0,0}, btm::math::dvec3{0,0,0}, btm::math::dvec3{0,0,0}, btm::math::dvec3{0,0,0}
            };
        }

        // Opposite faces:
        // N0 opposite face (b,c,d)
        btm::math::dvec3 n0 = btm::math::cross(t.c - t.b, t.d - t.b);
        // N1 opposite face (a,d,c)
        btm::math::dvec3 n1 = btm::math::cross(t.d - t.a, t.c - t.a);
        // N2 opposite face (a,b,d)
        btm::math::dvec3 n2 = btm::math::cross(t.b - t.a, t.d - t.a);
        // N3 opposite face (a,c,b)
        btm::math::dvec3 n3 = btm::math::cross(t.c - t.a, t.b - t.a);

        double inv6V = 1.0 / v6;

        ShapeFunctionGradients g;
        g.gradN0 = n0 * inv6V;
        g.gradN1 = n1 * inv6V;
        g.gradN2 = n2 * inv6V;
        g.gradN3 = n3 * inv6V;
        return g;
    }

} // namespace btm
