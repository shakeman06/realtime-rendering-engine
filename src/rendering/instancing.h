#pragma once

#include "GL/glew.h"
#include "glm/ext/matrix_float4x4.hpp"
#include <vector>

class Instancing
{
public:
    void initializeInstances(GLuint vao, const std::vector<glm::mat4>& matrices);
    void paintInstances(GLuint vao, int vertexCount) const;
    void finish();

private:
    std::vector<glm::mat4> m_instance_matrices;
    GLuint m_instance_vbo = 0;
};