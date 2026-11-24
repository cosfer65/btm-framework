#include "graphics_utils.h"

namespace btm::graphics {
    static btm::math::fvec3 _red = btm::math::fvec3(1, 0, 0);
    static btm::math::fvec3 _blue = btm::math::fvec3(0, 0, 1);
    static btm::math::fvec3 _green = btm::math::fvec3(0, 1, 0);
    static btm::math::fvec3 _yellow = btm::math::fvec3(1, 1, 0);
    static btm::math::fvec3 _magenta = btm::math::fvec3(1, 0, 1);
    static btm::math::fvec3 _cyan = btm::math::fvec3(0, 1, 1);
    static btm::math::fvec3 _white = btm::math::fvec3(1, 1, 1);
    static btm::math::fvec3 _black = btm::math::fvec3(0, 0, 0);
    static btm::math::fvec3 _gray = btm::math::fvec3(0.5f, 0.5f, 0.5f);
    static std::vector<btm::math::fvec3> colors = { _red, _blue, _green, _yellow, _magenta, _cyan, _white, _black, _gray };

    const btm::math::fvec3& color(int index) {
        if (index < 0 || index >= static_cast<int>(colors.size())) {
            return _white; // default to white if index is out of bounds
        }
        return colors[index];
    }

    const btm::math::fvec3& red() {
        return _red;
    }
    const btm::math::fvec3& blue() {
        return _blue;
    }
    const btm::math::fvec3& green() {
        return _green;
    }
    const btm::math::fvec3& yellow() {
        return _yellow;
    }
    const btm::math::fvec3& magenta() {
        return _magenta;
    }
    const btm::math::fvec3& cyan() {
        return _cyan;
    }
    const btm::math::fvec3& white() {
        return _white;
    }
    const btm::math::fvec3& black() {
        return _black;
    }
    const btm::math::fvec3& gray() {
        return _gray;
    }
}