#ifndef PHYSIC_H
#define PHYSIC_H

#include <vector>
#include <glm/glm.hpp>

struct Ball {
  public:
    glm::vec3 center_pos;
    float radius;
    float v = 0.0f;
    float potential_e;
    float m = 1.0f;
};

class Gravity {
  public:
    Gravity() {}

    float g = 981; // 9.81 * 100 pixel per second squared

    void freefall_calculation(Ball &object, double delta) {
        object.center_pos.y += object.v * delta;
        object.v += -g * delta;
        object.potential_e -= object.m * object.center_pos.y * g;
    };

    float check_bound(Ball &object, float ground_lv, float max_pe) {
        if (object.center_pos.y - object.radius <= ground_lv &&
            object.potential_e == -max_pe) {
            max_pe = std::exp(max_pe);
        }
    }

    float max_potential_energy(Ball &object, float init_pos, float ground_lv) {
        return object.m * (init_pos - ground_lv) * g;
    }
};

class Collision {
  public:
    float g = 981;

    void restitution(Ball &object, double delta, float ground_lv,
                     float max_pe) {
        object.v = 0.0f;
        if (object.potential_e == 0.0 and max_pe > 0) {
            object.center_pos.y += object.v * delta;
            object.v += g * delta;

            object.kinetic_e -= (object.v * object.v) / 2;
        } else {
            object.center_pos.y = ground_lv + object.radius;
        }
    }

    float max_potential_energy(Ball &object, float init_pos, float ground_lv) {
        return object.m * (init_pos - ground_lv) * g;
    }
};

#endif