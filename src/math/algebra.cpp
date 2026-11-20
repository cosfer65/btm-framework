#pragma once

#include <tuple>
#include "matrix.h"

namespace btm::math {
    bool solve_quadratic(double a, double b, double c, std::tuple<double, double>& res) {
        double d = b * b - 4 * a * c;
        if (d < 0)
            return false;
        double x1 = (-b + std::sqrt(d)) / (2 * a);
        double x2 = (-b - std::sqrt(d)) / (2 * a);
        if (x1>x2)
			std::swap(x1, x2);
        res = std::make_tuple(x1, x2);
        return true;
    }

    bool cholesky_solve_3x3(const basematrix<double, 3, 3>& A, const basematrix<double, 3, 1>& b, basematrix<double, 3, 1>& x)
    {
        // lower-triangular L (row-major 3x3, store only lower part)
        double L[9] = { 0.0 };
        const double reg = TOLLERANCE<double>; // small regularization value

        // Cholesky decomposition A = L * L^T
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j <= i; ++j) {
                double sum = 0.0;
                for (int k = 0; k < j; ++k)
                    sum += L[i * 3 + k] * L[j * 3 + k];

                double a_ij = A[i * 3 + j];
                double val = a_ij - sum;

                if (i == j) {
                    // diagonal
                    if (val <= 0.0) {
                        // Regularize to avoid sqrt of non-positive number.
                        // This preserves numeric stability for near-singular cases.
                        val += reg;
                    }
                    if (val <= 0.0) // still non-positive -> fail
                        return false;
                    L[i * 3 + j] = std::sqrt(val);
                }
                else {
                    // off-diagonal
                    double ljj = L[j * 3 + j];
                    if (std::fabs(ljj) < TOLLERANCE<double>) {
                        // ill-conditioned, fail
                        return false;
                    }
                    L[i * 3 + j] = val / ljj;
                }
            }
        }

        // Forward substitution: L * y = b
        double y[3] = { 0.0 };
        for (int i = 0; i < 3; ++i) {
            double s = b[i];
            for (int k = 0; k < i; ++k)
                s -= L[i * 3 + k] * y[k];
            double lii = L[i * 3 + i];
            if (std::fabs(lii) < TOLLERANCE<double>) return false;
            y[i] = s / lii;
        }

        // Backward substitution: L^T * x = y
        for (int i = 2; i >= 0; --i) {
            double s = y[i];
            for (int k = i + 1; k < 3; ++k)
                s -= L[k * 3 + i] * x[k];
            double lii = L[i * 3 + i];
            if (std::fabs(lii) < TOLLERANCE<double>) return false;
            x[i] = s / lii;
        }

        return true;
    }

    void least_squares(const double* second_fundamental, double* e_f_g)
    {
        // N is the 6x1 RHS vector storing measured normal differences second_fundamental[0..5]
        basematrix<double, 6, 1> N({ second_fundamental[0],second_fundamental[1],second_fundamental[2],
                        second_fundamental[3],second_fundamental[4],second_fundamental[5] });
        // E is the 6x3 matrix storing the local edge differences second_fundamental[6..17]
        // arranged as rows: [du1 dv1 0 0 du1 dv1; du2 dv2 0 0 du2 dv2; du3 dv3 0 0 du3 dv3]
        basematrix<double, 6, 3> E({ second_fundamental[6], second_fundamental[7],0,0,second_fundamental[6],second_fundamental[7] ,
                       second_fundamental[8], second_fundamental[9],0,0,second_fundamental[8],second_fundamental[9] ,
                      second_fundamental[10], second_fundamental[11],0,0,second_fundamental[10],second_fundamental[11] });

        // Transpose of E (3x6)
        basematrix<double, 3, 6> Trans_E = E.transpose();
        // Compute normal equations components
        basematrix<double, 3, 3> tr_x_e = Trans_E * E;           // yields the symmetric 3x3 normal matrix -> E^T * E (3x3)
        basematrix<double, 3, 1> rhs = Trans_E * N;              // accumulates  E^T * N (3x1)
        basematrix<double, 3, 1> sol;                            // will hold [ee ff gg]^T
        // Solving tr_x_e * sol = rhs recovers[ee, ff, gg] ^ T.
        // Cholesky is used because E^T*E is symmetric positive semi-definite.
        if (!cholesky_solve_3x3(tr_x_e, rhs, sol)) {
            // If the first solve fails(e.g., because E^T*E is near-singular), 
            // the diagonal gets a tiny TOLLERANCE<double> bump, 
            // effectively applying Tikhonov regularization, and the solve is retried.
            basematrix<double, 3, 3> reg = tr_x_e;
            for (int i = 0; i < 3; ++i) reg[i * 3 + i] += TOLLERANCE<double>;
            cholesky_solve_3x3(reg, rhs, sol);
        }

        e_f_g[0] = sol[0];
        e_f_g[1] = sol[1];
        e_f_g[2] = sol[2];
    }
};
