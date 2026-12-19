#ifndef PHYSIC_H
#define PHYSIC_H

#include <glm/glm.hpp>

struct Ball {
  public:
    glm::vec3 center_pos;
    float radius;
};

class Gravity {
  public:
    Gravity() {}

    float g = 981; // 9.81 * 100 pixel per second squared
    float v = 0.0;
    float terminal_v = 60.0f;

    void freefall_calculation(Ball &object, double delta) {
        object.center_pos.y += v * delta;
        v += -g * delta;
    };

    void check_bound(Ball &object, float ground_lv) {
        if (object.center_pos.y - object.radius <= ground_lv) {
            object.center_pos.y = ground_lv + object.radius;
            v = 0.0f;
        }
    }

    float adaptive_height(glm::vec3 p0, float ground_lv) {
        float res;
        if (p0.y > 0)
            res = ground_lv - p0.y;
        else
            res = ground_lv + p0.y;
        return res;
    }
};

class Collision {};

#endif