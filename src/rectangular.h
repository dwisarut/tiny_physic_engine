#ifndef RECTANGULAR_H
#define RECTANGULAR_H
#define GLM_ENABLE_EXPERIMENTAL

#include <glm/glm.hpp>
#include "glm/ext.hpp"
#include <vector>

class Box3D {
  public:
    float x, y, z;
    float s, t;

    Box3D() {};

    void DrawBox() {}
};

class Rectangle {
    using vec3 = glm::vec3;
    using array_vec3 = std::vector<vec3>;

  public:
    Rectangle() {};

    array_vec3 drawRectangle(vec3 center, float side, float width) {}
};

#endif