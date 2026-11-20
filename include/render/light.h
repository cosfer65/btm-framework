#pragma once

#include "vector.h"
#include "shaders.h"

namespace btm::graphics {
    class gl_light {
    protected:
        btm::math::fvec3 position;
        btm::math::fvec3 direction;
        btm::math::fvec3 color;
    public:
        gl_light()
            : position(btm::math::fvec3(-20, 20, 50)),
              direction(btm::math::fvec3(1, 1, 1).normalize()),
              color(btm::math::fvec3(1.0f)) {
        }
        ~gl_light() {
        }

        void set_color(const btm::math::fvec3& a) {
            color = a;
        }

        btm::math::fvec3 get_color() {
            return color;
        }

        void set_direction(const btm::math::fvec3& d) {
            direction = d;
            direction.normalize();
        }

        btm::math::fvec3 get_direction() {
            return direction;
        }

        void set_position(const btm::math::fvec3& p) {
            position = p;
        }

        btm::math::fvec3 get_position() {
            return position;
        }

        void apply(gl_shader* shdr) {
            shdr->set_uniform("light_position", position);
            shdr->set_uniform("light_direction", direction);
            shdr->set_uniform("light_color", color);
        }
    };
}
