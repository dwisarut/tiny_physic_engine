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

    float g = 9.81;
    float v = 0.0;
    float terminal_v = 60.0f;

    void freefall_calculation(Ball &object, double delta) {
        object.center_pos.y += v * delta;
        v += -g * delta;
    };
};

class Collision {};

#endif