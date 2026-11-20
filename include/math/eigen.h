#pragma once

namespace btm::math {
    /////////////////////////////////////////////////////////////
    /**
     * @brief Computes eigenvalues and eigenvectors of a 2x2 symmetric matrix.
     *
     * Given a symmetric matrix S = [a b; b c], this function computes its eigenvalues
     * and corresponding eigenvectors using the characteristic polynomial approach.
     *
     * @param a Element (0,0) of the matrix
     * @param b Off-diagonal element (0,1) and (1,0)
     * @param c Element (1,1) of the matrix
     * @param[out] l1 First eigenvalue (larger)
     * @param[out] l2 Second eigenvalue (smaller)
     * @param[out] v1x X-component of first eigenvector
     * @param[out] v1y Y-component of first eigenvector
     * @param[out] v2x X-component of second eigenvector
     * @param[out] v2y Y-component of second eigenvector
     *
     * @note The eigenvectors are normalized and orthogonal.
     */
    inline void eigenSymmetric2x2(double a, double b, double c,
        double& l1, double& l2,
        double& v1x, double& v1y,
        double& v2x, double& v2y);
}