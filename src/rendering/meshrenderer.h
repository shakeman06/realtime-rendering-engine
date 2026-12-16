#ifndef MESHRENDERER_H
#define MESHRENDERER_H

#include <GL/glew.h>
#include <vector>

class MeshRenderer
{
public:
    void initialize();
    void upload(const std::vector<float> &data);
    void paint() const;
    void finish();

    // needed to attach instance data to this mesh
    GLuint vao() const { return m_vao; }
    GLsizei vertexCount() const { return m_vertexCount; }

private:
    GLuint m_vao = 0;
    GLuint m_vbo = 0;
    GLsizei m_vertexCount = 0;
};

#endif