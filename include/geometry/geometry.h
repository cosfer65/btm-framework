#pragma once

#include "algebra.h"
#include "base_definitions.h"
#include "vector.h"

namespace btm::geometry {
    /**
     * @brief Calculates the unit normal vector of a plane defined by three points
     * in counter-clockwise order.
     * @tparam double Numeric type.
     * @param vP1 First point.
     * @param vP2 Second point.
     * @param vP3 Third point.
     * @return Unit normal vector.
     */
   inline btm::math::dvec3 calc_normal(const btm::math::dpoint3& vP1, const btm::math::dpoint3& vP2, const btm::math::dpoint3& vP3) {
        btm::math::dvec3 vNormal;
        btm::math::dvec3 vV1(vP2 - vP1);
        btm::math::dvec3 vV2(vP3 - vP1);
        vNormal = btm::math::cross(vV1, vV2);
        vNormal = btm::math::normalize(vNormal);
        return vNormal;
    }

    /**
     * @brief Calculates the area of a triangle using Heron's formula.
     * @tparam double Numeric type.
     * @param e1 First edge vector.
     * @param e2 Second edge vector.
     * @param e3 Third edge vector.
     * @return Area of the triangle.
     */
    inline double triangle_area(const btm::math::dvec3& e1, const btm::math::dvec3& e2, const btm::math::dvec3& e3) {
        double l1 = e1.length();
        double l2 = e2.length();
        double l3 = e3.length();

        double s = 0.5f * (l1 + l2 + l3); // s ---> semiperimeter
        double v = s * (s - l1) * (s - l2) * (s - l3);
        double area = (double)sqrt(v);
        if (isnan(area))
            return 0;
        return area;
    }

    /**
     * @brief Computes the tangent of an angle, with a check for values near pi/2.
     * @tparam double Numeric type.
     * @param a Angle in radians.
     * @return Tangent value or 1000 if near pi/2.
     */
    inline double tangent(double a) {
        if (fabs(fabs(a) - btm::math::HALF_PI<double>) > btm::math::TOLLERANCE<double>)
            return (double)tan(a);
        return double(1000);
    }

    /**
     * @brief Calculates the angle between two vectors.
     * @tparam double Numeric type.
     * @param edge1 First vector.
     * @param edge2 Second vector.
     * @return Angle in radians.
     */
    inline double vector_angle(const btm::math::dvec3& edge1, const btm::math::dvec3& edge2) {
        double cos_of_angle = btm::math::dot(edge1, edge2) * (1 / (edge1.length() * edge2.length()));
        double angle1 = double(acos(cos_of_angle));
        return angle1;
    }

    inline double dihedralAngle(const btm::math::dvec3& n1, const btm::math::dvec3& n2)
    {
        double d = btm::math::dot(n1, n2);
        double n = n1.length() * n2.length();

        // Protect against floating‑point drift
        double c = std::max(double(-1), std::min(double(1), d / n));

        double theta = std::acos(c);          // angle between normals
        double dihedral = std::min(theta, double(btm::math::PI<double>) - theta); // acute dihedral angle

        return dihedral;
    }

    /**
     * @brief Computes the cotangent of the angle at point a formed by points b and
     * c.
     *
     * This function interprets the input points as forming two vectors ba = b - a'
     * and bc = c - a' that share the common vertex at 'a'. It then computes the
     * cotangent of the angle between these two vectors using the relation:
     *
     *     cot(theta) = (ba * bc) / ||ba ? bc||
     *
     * A small cross-product length (below 'TOLLERANCE<double>') is treated as a
     * degenerate case and results in a return value of 'double(0)'.
     *
     * @tparam double Numeric type used for coordinates and computations.
     * @param a Vertex point at which the angle is measured.
     * @param b First point defining the first edge of the angle.
     * @param c Second point defining the second edge of the angle.
     * @return Cotangent of the angle at point 'a', or 'double(0)' for degenerate
     * configurations.
     */
    inline double cotangent(const btm::math::dvec3& a, const btm::math::dvec3& b, const btm::math::dvec3& c) {
        btm::math::dvec3 ba = b - a;
        btm::math::dvec3 bc = c - a;
        btm::math::dvec3 cross = btm::math::cross(ba, bc);
        double cross_len = cross.length();
        if (cross_len < btm::math::TOLLERANCE<double>)
            return double(0); // degenerate case
        return btm::math::dot(ba, bc) / cross_len;
    }

    /**
     * @brief Computes the interior angle at vertex pa for the triangle (pa, pb,
     * pc).
     *
     * The function constructs two edge vectors 'u = pb - pa' and 'v = pc - pa',
     * both originating from the vertex 'pa'. It then computes the angle between
     * them using the standard dot-product relation:
     *
     *     cos(theta) = (u * v) / (||u|| * ||v||)
     *
     * The cosine value is clamped to the range [-1, 1] to improve numerical
     * robustness before applying 'std::acos'. If either edge vector has zero
     * length, the configuration is treated as degenerate and 'double(0)' is returned.
     *
     * @tparam double Numeric type used for coordinates and computations.
     * @param pa Vertex point at which the corner angle is measured.
     * @param pb Second point defining the first incident edge.
     * @param pc Third point defining the second incident edge.
     * @return Corner angle at 'pa' in radians, or 'double(0)' for degenerate
     * configurations.
     */
    inline double corner_angle(const btm::math::dvec3& pa, const btm::math::dvec3& pb, const btm::math::dvec3& pc) {
        btm::math::dvec3 u = pb - pa;
        btm::math::dvec3 v = pc - pa;

        double lu = u.length();
        double lv = v.length();

        if (lu == double(0) || lv == double(0))
            return double(0); // degenerate case

        double cosang = btm::math::dot(u, v) / (lu * lv);

        // Clamp for numerical safety
        cosang = double(std::max<double>(-1.0, std::min<double>(1.0, cosang)));

        return double(std::acos(cosang));
    }

    /**
     * @brief Tests whether two pairs of vectors define coplanar directions.
     *
     * Given two vector pairs '(u_f, v_f)' and '(u_p, v_p)', this function checks if
     * the planes spanned by each pair are the same (or nearly the same) by
     * comparing their normals. It computes:
     *
     *   - 'cross1 = u_f * v_f' : normal to the first plane
     *   - 'cross2 = u_p * v_p' : normal to the second plane
     *   - 'cross_res = cross1 * cross2'
     *
     * If 'cross_res' has near-zero length (less than 'TOLLERANCE<double>'), the two
     * normals are considered parallel or anti-parallel, and the vector pairs are
     * treated as coplanar.
     *
     * @tparam double Numeric type used for coordinates and computations.
     * @param u_f First vector of the reference pair.
     * @param v_f Second vector of the reference pair.
     * @param u_p First vector of the pair to be tested.
     * @param v_p Second vector of the pair to be tested.
     * @return 'true' if the vector pairs are coplanar within tolerance, otherwise
     * 'false'.
     */
    inline bool isCoplanar(const btm::math::dvec3& u_f, const btm::math::dvec3& v_f, const btm::math::dvec3& u_p, const btm::math::dvec3& v_p) {
        btm::math::dvec3 cross1 = btm::math::cross(u_f, v_f);
        btm::math::dvec3 cross2 = btm::math::cross(u_p, v_p);
        btm::math::dvec3 cross_res = btm::math::cross(cross1, cross2);
        return cross_res.length() < btm::math::TOLLERANCE<double>;
    }

    /**
     * @brief Constructs a local orthonormal tangent frame (u, v) for a given
     * normal.
     *
     * This function builds two tangent vectors `u` and `v` that are:
     *   - orthogonal to the input `normal` (i.e., lie in the plane perpendicular to
     * it),
     *   - mutually orthogonal to each other (forming a right-handed local frame
     * when combined with `normal`),
     *   - chosen in a numerically stable way by handling near-axis-aligned normals
     *     as special cases.
     *
     * The resulting frame can be used as a 2D parameterization basis (local UV
     * coordinates) on a surface for tasks such as curvature computation, texture
     * mapping, or local differential-geometry operations.
     *
     * For robustness:
     *   - The function first checks that the input `normal` is non-degenerate
     *     (its length must be at least `TOLLERANCE<float>`); otherwise it returns
     * `false`.
     *   - If the normal is nearly aligned with the major axes (Z or Y), fixed
     *     axis-aligned vectors are used for `u` and `v` to avoid numerical issues.
     *   - In the general case, `u` and `v` are constructed algebraically from the
     *     components of `normal` and then normalized.
     *
     * @tparam double Numeric type used for coordinates and computations.
     * @param normal Input normal vector that defines the plane's orientation.
     * @param u Output tangent vector lying in the plane perpendicular to `normal`.
     * @param v Output tangent vector lying in the plane perpendicular to `normal`
     *          and orthogonal to `u`.
     * @return `true` if a valid tangent frame is constructed, `false` if the input
     *         `normal` is too small (degenerate).
     */
    inline bool create_uv_reference_plane(const btm::math::dvec3& normal, btm::math::dvec3& u, btm::math::dvec3& v) {
        // Check for degenerate normal
        if (normal.length() < btm::math::TOLLERANCE<float>)
            return false;

        // Handle special cases where normal is aligned with major axes
        if (fabs(normal.z()) > 0.95f) {
            u = btm::math::dvec3(1, 0, 0);
            v = btm::math::dvec3(0, 1, 0);
        }
        else if (fabs(normal.y()) > 0.95f) {
            u = btm::math::dvec3(1, 0, 0);
            v = btm::math::dvec3(0, 0, 1);
        }
        // General case
        else {
            u = btm::math::dvec3(normal.y(), -normal.x(), 0);
            v = btm::math::dvec3(normal.x() * normal.z(), normal.y() * normal.z(),
                -normal.x() * normal.x() - normal.y() * normal.y());
            u.normalize();
            v.normalize();
        }
        return true;
    }
} // namespace btm
