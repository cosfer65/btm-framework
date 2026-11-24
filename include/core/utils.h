#pragma once

namespace btm {
    void debug_out(const char* prompt, float var);
    void __cdecl odprintf(const char* format, ...);


    template <typename T>
    T mix(T a, T b, float t) {
        return a * (1.0f - t) + b * t;
    }

    template <typename T, typename U>
    T mix(T a, T b, T c, U t)
    {
        U w1 = (U(1.0) - t) * (U(1.0) - t);
        U w2 = U(2.0) * t * (U(1.0) - t);
        U w3 = t * t;
        return a * w1 + b * w2 + c * w3;
    }
}
