#include "rendering/shapes/shapes.h"

#include <algorithm>

void shapes::updateParams(int p1, int p2) {
    m_vertexData = std::vector<float>();
    m_param1 = std::max(p1, minP1);
    m_param2 = std::max(p2, minP2);
    setVertexData();
}

void shapes::insertVec3(std::vector<float> &data, glm::vec3 v) {
    data.push_back(v.x);
    data.push_back(v.y);
    data.push_back(v.z);
}