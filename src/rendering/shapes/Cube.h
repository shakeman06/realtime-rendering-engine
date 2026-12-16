#pragma once

#include <vector>
#include <glm/glm.hpp>
#include "shapes.h"

class Cube : public shapes
{
public:
    Cube();
    std::vector<float> generateShape() { return m_vertexData; }

private:
    void setVertexData() override;
    void makeTile(glm::vec3 topLeft,
                  glm::vec3 topRight,
                  glm::vec3 bottomLeft,
                  glm::vec3 bottomRight);
    void makeFace(glm::vec3 topLeft,
                  glm::vec3 topRight,
                  glm::vec3 bottomLeft,
                  glm::vec3 bottomRight);

    int minP1 = 1;
    int minP2 = 1;
};
