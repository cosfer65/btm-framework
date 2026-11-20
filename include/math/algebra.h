#pragma once

#include <tuple>
#include "matrix.h"

namespace btm::math {
    /**
     * @brief Solves the quadratic equation a*x^2 + b*x + c = 0.
     *
     * This function computes the real roots of a quadratic equation with coefficients a, b, and c.
     * If the discriminant is negative, the equation has no real roots and the function returns false.
     * Otherwise, the roots are stored in the provided tuple 'res' as (x1, x2).
     *
     * @tparam T Numeric type for coefficients and roots (e.g., float, double).
     * @param a Coefficient of x^2.
     * @param b Coefficient of x.
     * @param c Constant term.
     * @param res Tuple to store the two real roots (x1, x2) if they exist.
     * @return true if real roots exist, false otherwise.
     */
    bool solve_quadratic(double a, double b, double c, std::tuple<double, double>& res);

    // Solve 3x3 system A x = b using Cholesky (A symmetric 3x3).
    // - A : basematrix<T,3,3> or raw row-major 3x3 via operator[]
    // - b : basematrix<T,3,1> RHS
    // - x : basematrix<T,3,1> output
    bool cholesky_solve_3x3(const basematrix<double, 3, 3>& A, const basematrix<double, 3, 1>& b, basematrix<double, 3, 1>& x);

    /**
     * @brief Recovers second fundamental form coefficients (e, f, g) from sampled data via least squares.
     *
     * This routine solves a small overdetermined linear system to estimate the per-triangle
     * second fundamental form entries '(e, f, g)' from preassembled measurements stored in
     * 'second_fundamental'. The system is built as:
     *
     *   E * [e f g]^T ? N
     *
     * where:
     *   - 'N' is a '6x1' vector of measured normal differences (finite differences in normal space),
     *   - 'E' is a '6x3' matrix encoding local '(du, dv)' edge parameter differences.
     *
     * The least-squares solution is obtained via the normal equations:
     *
     *   (E^T * E) * [e f g]^T = E^T * N
     *
     * and solved using the Cholesky-based solver 'cholesky_solve_3x3'. If the normal matrix
     * 'E^T * E' is near-singular or ill-conditioned, a tiny diagonal regularization
     * ('TOLLERANCE<T>') is applied (Tikhonov regularization) and the system is solved again.
     *
     * Input layout (second_fundamental):
     *   - 'second_fundamental[0..5]'   : N (6 components of measured normal differences)
     *   - 'second_fundamental[6..11]'  : three '(du, dv)' pairs, one per triangle edge:
     *        [du1, dv1, du2, dv2, du3, dv3]
     *
     * Internal assembly:
     *   - 'N' is assembled as a 'basematrix<T, 6, 1>' from 'second_fundamental[0..5]'.
     *   - 'E' is assembled as a 'basematrix<T, 6, 3>' from the three '(du, dv)' pairs
     *     following the documented row pattern:
     *
     *       [du1 dv1 0  0 du1 dv1;
     *        du2 dv2 0  0 du2 dv2;
     *        du3 dv3 0  0 du3 dv3]
     *
     *     (compactly encoded in row-major form through the constructor initializer list).
     *
     * Output layout (e_f_g):
     *   - On return, 'e_f_g[0]' = e, 'e_f_g[1]' = f, 'e_f_g[2]' = g.
     *
     * @tparam T
     *   Scalar numeric type used for all computations (e.g., 'float', 'double').
     *
     * @param second_fundamental
     *   Pointer to a contiguous array holding the per-triangle second fundamental form
     *   measurements. It must contain at least 12 entries:
     *     - indices '0..5'  : normal-difference samples forming the RHS vector N;
     *     - indices '6..11' : three '(du, dv)' pairs describing local parameter-space edge
     *                         directions used to build the design matrix E.
     *
     * @param e_f_g
     *   Pointer to an array of 3 elements where the estimated second fundamental form
     *   coefficients will be written:
     *     - 'e_f_g[0]' := e
     *     - 'e_f_g[1]' := f
     *     - 'e_f_g[2]' := g
     *
     * @note
     *   This helper assumes that the input data has already been assembled consistently
     *   in the correct local parameterization of the triangle. It does not perform any
     *   validation of geometry or parameterization consistency; it only performs the
     *   small linear-algebra solve.
     *
     * @warning
     *   If both the unregularized and the regularized Cholesky solves fail (e.g., in
     *   highly degenerate geometric configurations), 'e_f_g' will still be written
     *   with the contents of the last attempted solution, which may be undefined or
     *   numerically unstable. Callers may want to extend this function to propagate
     *   a success/failure flag if they need robust error handling.
     */
    void least_squares(const double* second_fundamental, double* e_f_g);
};
