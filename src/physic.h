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

            if (max_pe > 10)
                max_pe = 0.5 * max_pe;
            else
                max_pe = 0;
        }
    }
};

class Collision {
  public:
    float g = 981;

    void restitution(Ball &object, double delta, float ground_lv,
                     float max_pe) {
        object.v = 0.0f;
        if (object.potential_e == 0.0 && max_pe > 0) {
            object.center_pos.y += object.v * delta;
            object.v += g * delta;

            object.potential_e +=
                object.m * g * (object.center_pos.y - ground_lv);
        } else {
            object.center_pos.y = ground_lv + object.radius;
            object.v = 0;
        }
    }

    float max_potential_energy(Ball &object, float init_pos, float ground_lv) {
        return object.m * (init_pos - ground_lv) * g;
    }
};

#endif