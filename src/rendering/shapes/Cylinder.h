#pragma once

#include <vector>
#include <glm/glm.hpp>
#include "shapes.h"

class Cylinder : public shapes
{
public:
    Cylinder();
    std::vector<float> generateShape() { return m_vertexData; }

private:
    void setVertexData() override;

    void makeCapSlice(float currentTheta, float nextTheta);
    void makeSideSlice(float currentTheta, float nextTheta);
    void makeWedge(float currentTheta, float nextTheta);

    float m_radius = 0.5;

    void makeCapTile(glm::vec3 topLeft,
                     glm::vec3 topRight,
                     glm::vec3 bottomLeft,
                     glm::vec3 bottomRight);

    void makeSideTile(glm::vec3 topLeft, glm::vec3 topRight,
                       glm::vec3 bottomLeft, glm::vec3 bottomRight);

    int minP1 = 1;
    int minP2 = 3;

};
