#pragma once

#undef min
#undef max
#define _USE_MATH_DEFINES
#include <math.h>

/**
 * @namespace btm
 * @brief Contains mathematical constants and utility functions for numerical computations.
 */
namespace btm::math {
#if 0
    just for reference
    #define M_E        2.71828182845904523536   // e
    #define M_LOG2E    1.44269504088896340736   // log2(e)
    #define M_LOG10E   0.434294481903251827651  // log10(e)
    #define M_LN2      0.693147180559945309417  // ln(2)
    #define M_LN10     2.30258509299404568402   // ln(10)
    #define M_PI       3.14159265358979323846   // pi
    #define M_PI_2     1.57079632679489661923   // pi/2
    #define M_PI_4     0.785398163397448309616  // pi/4
    #define M_1_PI     0.318309886183790671538  // 1/pi
    #define M_2_PI     0.636619772367581343076  // 2/pi
    #define M_2_SQRTPI 1.12837916709551257390   // 2/sqrt(pi)
    #define M_SQRT2    1.41421356237309504880   // sqrt(2)
    #define M_SQRT1_2  0.707106781186547524401  // 1/sqrt(2)
#endif

    /**
        * @brief Mathematical constant PI (�).
        * @tparam T Numeric type.
        */
    template <typename T>
    constexpr T PI = T(M_PI);

    /**
     * @brief Mathematical constant 2�.
     * @tparam T Numeric type.
     */
    template <typename T>
    constexpr T TWO_PI = T(2 * M_PI);

    /**
     * @brief Mathematical constant �/2.
     * @tparam T Numeric type.
     */
    template <typename T>
    constexpr T HALF_PI = T(M_PI_2);

    /**
     * @brief Conversion factor from degrees to radians (�/180).
     * @tparam T Numeric type.
     */
    template <typename T>
    constexpr T PID180 = T(M_PI / 180);

    /**
     * @brief Conversion factor from radians to degrees (180/�).
     * @tparam T Numeric type.
     */
    template <typename T>
    constexpr T PID180INV = T(180 / M_PI);

    /**
     * @brief Small epsilon value for floating-point comparisons.
     * @tparam T Numeric type.
     */
    template <typename T>
    constexpr T EPSILON = T(1e-6);

    /**
     * @brief Square of the epsilon value.
     * @tparam T Numeric type.
     */
    template <typename T>
    constexpr T EPSILON_SQ = T(1e-12);

    /**
     * @brief Tolerance value for floating-point comparisons.
     * @tparam T Numeric type.
     */
    template <typename T>
    constexpr T TOLLERANCE = T(EPSILON<T>);

    /**
     * @brief Square of the tolerance value.
     * @tparam T Numeric type.
     */
    template <typename T>
    constexpr T TOLLERANCE_SQ = T(EPSILON_SQ<T>);

    /**
     * @brief Returns the sign of a value.
     * @tparam T Numeric type.
     * @param val Value to check.
     * @return 1 if positive, -1 if negative, 0 if zero.
     */
    template <typename T>
    int sign(T val) {
        return (T(0) < val) - (val < T(0));
    }

    /**
     * @brief Converts degrees to radians.
     * @tparam T Numeric type.
     * @param deg Angle in degrees.
     * @return Angle in radians.
     */
    template <typename T>
    T deg_to_rad(T deg) {
        return T(deg * PID180<T>);
    }
#define dtr deg_to_rad

    /**
     * @brief Converts radians to degrees.
     * @tparam T Numeric type.
     * @param rad Angle in radians.
     * @return Angle in degrees.
     */
    template <typename T>
    T rad_to_deg(T rad) {
        return T(rad * PID180INV<T>);
    }
#define rtd rad_to_deg

    /**
     * @brief Approximates a real number to the nearest integer.
     * @tparam T Numeric type.
     * @param d Real value.
     * @return Nearest integer.
     */
    template <typename T>
    int dti(T d) {
        return (int)floor(d + T(0.5));
    }

    /**
     * @brief Returns the sign of a value (alternative to sign).
     * @tparam T Numeric type.
     * @param val Value to check.
     * @return 1 if positive, -1 if negative, 0 if zero.
     */
    template <typename T>
    int sgn(T val) {
        return (T(0) < val) - (val < T(0));
    }

    template <typename T>
    inline T clamp(T x, T a, T b) {
        return std::max(a, std::min(b, x));
    }

    template <typename T>
    inline T random_nummer(T min, T max) {
        T random = static_cast<T>(std::rand()) / static_cast<T>(RAND_MAX);
        return min + random * (max - min);
    }

    template <typename T>
    inline bool value_close(T a, T b, T tol = T(0.001)) {
         //T(TOLLERANCE<T>)) {
        return std::abs(a - b) < tol;
    }
}
