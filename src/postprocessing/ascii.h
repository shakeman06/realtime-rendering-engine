#pragma once

#include "GL/glew.h"

class ASCII
{
public:
    void initialize();
    void bind(int width, int height);
    void unbind();
    void finish();

    GLuint getShader() const;

private:
    GLuint m_ascii_atlas;
    GLuint m_ascii_shader;
    float m_cellSize;
};