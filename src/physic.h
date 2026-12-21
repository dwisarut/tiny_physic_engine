#ifndef PHYSIC_H
#define PHYSIC_H

#include <glm/glm.hpp>

struct Ball {
  public:
    glm::vec3 center_pos;
    float radius;
    float v;
};

class Gravity {
  public:
    Gravity() {}

    float g = 981; // 9.81 * 100 pixel per second squared

    void freefall_calculation(Ball &object, double delta) {
        object.center_pos.y += object.v * delta;
        object.v += -g * delta;
    };

    void check_bound(Ball &object, float ground_lv) {
        if (object.center_pos.y - object.radius <= ground_lv) {
            object.center_pos.y = ground_lv + object.radius;
            object.v = 0.0f;
        }
    }
};

class Collision {};

#endif