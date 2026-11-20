#pragma once

#include <vector>

#include "vector.h"

namespace btm::curvature {
    struct VertexCurvature {
        double kmin; // principal min
        double kmax; // principal max;

        double mean;     // Mean curvature H = (k_1 + k_2) / 2.
        double gaussian; // Gaussian curvature K = k_1 * k_2.

        /// Principal directions corresponding to 'principal_curvatures'.
        btm::math::dvec3 kmin_dir;
        btm::math::dvec3 kmax_dir;

        btm::math::dvec3 meanCurvatureDir; // this can be computed as the normalized sum of the
        // principal curvature directions weighted by their
        // respective curvatures, i.e., (k_1 * k_1_dir + k_2 *
        // k_2_dir) / (k_1 + k_2), and it points in the
        // direction of the surface normal if the mean
        // curvature is positive (convex) and in the opposite
        // direction if the mean curvature is negative
        // (concave).

        // cached derived quantities for convenience
        /// Absolute value of the minimum principal curvature |k1|.
        double abs_kmin;
        /// Absolute value of the maximum principal curvature |k2|.
        double abs_kmax;
        /// Absolute value of mean curvature |H|.
        double absMeanCurvature;
        /// absolute value of Gaussian curvature.
        double absGaussCurvature;

        /// Sign of Gaussian curvature K (e.g., -1 for saddle, 0 for flat, 1 for
        /// elliptic).
        int signGauss;
        /// Sign of mean curvature H (e.g., -1 for concave, 0 for minimal, 1 for
        /// convex).
        int signMean;

        int curvature_map_value = -1; // for visualization purposes, e.g., 0 for negative curvature, 1 for
        // flat, 2 for positive curvature

        /// @brief Default-initialize all curvature values to zero and label to unknown.
        VertexCurvature()
            : kmin(0), kmax(0), mean(0), gaussian(0), abs_kmin(0), abs_kmax(0),
            absMeanCurvature(0), absGaussCurvature(0), signGauss(0), signMean(0) {}
        void reset() {
            kmin = 0;
            kmax = 0;
            mean = 0;
            gaussian = 0;
            abs_kmin = 0;
            abs_kmax = 0;
            absMeanCurvature = 0;
            absGaussCurvature = 0;
            signGauss = 0;
            signMean = 0;
        }
    };

    using CurvatureField = std::vector<VertexCurvature>;

    // surface/face types based on curvature
    enum class surface_type {
        unknown,

        planar,     // gaussian=0 && mean=0
        parabolic,  // gaussian=0 && mean<>0
        elliptic,   // gaussian>0 && mean<>0
        hyperbolic, // gaussian<0 && mean=anything

        boundary
    };


    struct FaceCurvature {
        surface_type type = surface_type::unknown;
        double kmin; // principal min
        double kmax; // principal max;

        double mean;     // Mean curvature H = (k_1 + k_2) / 2.
        double gaussian; // Gaussian curvature K = k_1 * k_2.
    };
    using FaceCurvatureField = std::vector<FaceCurvature>;

} // namespace btm