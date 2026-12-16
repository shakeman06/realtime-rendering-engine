#pragma once
#include <vector>
#include <glm/glm.hpp>

class shapes {
public:
    virtual ~shapes() = default;

    void updateParams(int param1, int param2);
    std::vector<float> generateShape() { return m_vertexData; }

protected:

    // genertaed with Claude (start)
    virtual void setVertexData() = 0;

    void insertVec3(std::vector<float> &data, glm::vec3 v);
    // generated with Claude (end)

    std::vector<float> m_vertexData;
    int m_param1 = 5;
    int m_param2 = 5;

    int minP1 = 3;
    int minP2 = 3;
};