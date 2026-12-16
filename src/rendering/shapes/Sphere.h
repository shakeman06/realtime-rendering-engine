#pragma once

#include <vector>
#include <glm/glm.hpp>
#include "shapes.h"

class Sphere : public shapes
{
public:
    Sphere();
    std::vector<float> generateShape() { return m_vertexData; }

private:
    void setVertexData() override;
    void makeTile(glm::vec3 topLeft,
                  glm::vec3 topRight,
                  glm::vec3 bottomLeft,
                  glm::vec3 bottomRight);
    void makeWedge(float currTheta, float nextTheta);
    void makeSphere();

    float m_radius = 0.5;

    int minP1 = 2;
    int minP2 = 3;
};
