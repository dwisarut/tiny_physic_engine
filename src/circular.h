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
  public:
    Circle() {}
    // ppq = Polygon per Quarter, a number of triangle per each quarter

    std::vector<glm::vec3> drawCircle(glm::vec3 center, float radius, int ppq) {
        quarter = 90.0f;
        each_angle = quarter / ppq;

        std::vector<glm::vec3> vertices;

        vertices.push_back(center);

        for (float i = 0.0; i < 360.0; i += each_angle) {
            float angle = glm::radians(i);
            float x = center.x + (radius * std::cos(angle));
            float y = center.y + (radius * std::sin(angle));

            vertices.push_back(glm::vec3(x, y, 0));
        }

        vertices.push_back(vertices[1]);

        return vertices;
    }

  private:
    float quarter;
    float each_angle;
};

#endif