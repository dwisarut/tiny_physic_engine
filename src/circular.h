#ifndef CIRCULAR_H
#define CIRCULAR_H
#define GLM_ENABLE_EXPERIMENTAL

#include <glm/glm.hpp>
#include "glm/ext.hpp"
#include <vector>

class Sphere {
  public:
    float x, y, z, xy; // vertex position
    float s, t;        // vertex coordinate
    float sector_step;
    float stack_step;
    float sector_angle, stack_angle;

    Sphere(const glm::vec3 center, float radius) {}

    void DrawSphere() {}
};

class Circle {
    using vec3 = glm::vec3;
    using array_vec3 = std::vector<glm::vec3>;

  public:
    Circle() {}
    // ppq = Polygon per Quarter, a number of triangle per each quarter

    array_vec3 drawCircle(vec3 center, float radius, int ppq) {
        quarter = 90.0f;
        each_angle = quarter / ppq;

        array_vec3 vertices;

        vertices.push_back(center);

        for (float i = 0.0; i < 360.0; i += each_angle) {
            float angle = glm::radians(i);
            float x = center.x + (radius * std::cos(angle));
            float y = center.y + (radius * std::sin(angle));

            vertices.push_back(vec3(x, y, 0));
        }

        vertices.push_back(vertices[1]);

        return vertices;
    }

  private:
    float quarter;
    float each_angle;
};

#endif