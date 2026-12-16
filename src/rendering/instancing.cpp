#include "rendering/instancing.h"

void Instancing::initializeInstances(GLuint vao, const std::vector<glm::mat4>& matrices) {
    m_instance_matrices = matrices;

    glGenBuffers(1, &m_instance_vbo);
    glBindBuffer(GL_ARRAY_BUFFER, m_instance_vbo);
    glBufferData(GL_ARRAY_BUFFER, matrices.size() * sizeof(glm::mat4), matrices.data(), GL_STATIC_DRAW);

    glBindVertexArray(vao);

    for (int i = 0; i < 4; i++) {
        glEnableVertexAttribArray(i+2);
        glVertexAttribPointer(i+2, 4, GL_FLOAT, GL_FALSE,
                              sizeof(glm::mat4), (void*)((i * sizeof(glm::vec4))));
        glVertexAttribDivisor(i+2, 1);
    }

    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void Instancing::paintInstances(GLuint vao, int vertexCount) const {
    glBindVertexArray(vao);
    glDrawArraysInstanced(
        GL_TRIANGLES, 0, vertexCount, m_instance_matrices.size()
        );

    glBindVertexArray(0);
}

void Instancing::finish(){
    glDeleteBuffers(1, &m_instance_vbo);
}