#pragma once

#include "GL/glew.h"
#include <vector>
#include <string>
#include "postprocessing/ascii.h"
#include "postprocessing/bloom.h"

struct PostEffect {
    std::string name;
    GLuint shader;
    bool enabled = true;
};

class PostProcessing
{
public:
    void initialize(int width, int height, GLuint defaultFBO);
    void resize(int width, int height, GLuint defaultFBO);
    void finish();

    GLuint applyPingPong(GLuint texture);
    void paintTexture(GLuint texture, GLuint shader);

    GLuint getFBO() const;
    GLuint getTexture() const;
    GLuint getPassthroughShader() const;

    std::vector<PostEffect> m_effects;
    ASCII m_ascii;

private:
    void makeFBOA(GLuint defaultFBO);
    void makeFBOB(GLuint defaultFBO);
    void deleteFBOs();

    int m_fbo_width;
    int m_fbo_height;

    GLuint m_fbo_a;
    GLuint m_fbo_a_texture;
    GLuint m_fbo_a_renderbuffer;

    GLuint m_fbo_b;
    GLuint m_fbo_b_texture;

    GLuint m_passthrough_shader;
    GLuint m_tonemap_shader;
    Bloom m_bloom;

    GLuint m_fullscreen_vbo;
    GLuint m_fullscreen_vao;
};