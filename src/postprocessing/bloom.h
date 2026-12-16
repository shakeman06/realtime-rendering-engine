#pragma once

#include <GL/glew.h>
#include <array>

class Bloom
{
public:
    void initialize(int w, int h);
    void resize(int w, int h);
    GLuint apply(GLuint inputTexture);
    void finish();

    void setThreshold(float threshold);
    void setIntensity(float intensity);

private:
    void draw(GLuint framebuffer, GLuint shader, GLuint inputTexture);

    // Two blur targets and one target for the composited HDR image.
    std::array<GLuint, 3> m_framebuffers{};
    std::array<GLuint, 3> m_textures{};
    GLuint m_brightpass = 0;
    GLuint m_blur = 0;
    GLuint m_combine = 0;
    GLuint m_vao = 0;
    GLuint m_vbo = 0;
    int m_width = 0;
    int m_height = 0;
    float m_threshold = 1.0f;
    float m_intensity = 0.6f;
    int m_blurPasses = 2;
};
