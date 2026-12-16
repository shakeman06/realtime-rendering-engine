#include "postprocessing/bloom.h"
#include "rendering/shaderloader.h"

#include <algorithm>
#include <stdexcept>

void Bloom::initialize(int w, int h) {
    const char *vertex = ":/shaders/texture.vert";
    m_brightpass = ShaderLoader::createShaderProgram(vertex, ":/shaders/brightpass.frag");
    m_blur = ShaderLoader::createShaderProgram(vertex, ":/shaders/blur.frag");
    m_combine = ShaderLoader::createShaderProgram(vertex, ":/shaders/bloomcombine.frag");

    const GLfloat triangle[] = {
        -1.f, -1.f, 0.f, 0.f, 0.f,
         3.f, -1.f, 0.f, 2.f, 0.f,
        -1.f,  3.f, 0.f, 0.f, 2.f
    };
    GLint previousVAO, previousBuffer;
    glGetIntegerv(GL_VERTEX_ARRAY_BINDING, &previousVAO);
    glGetIntegerv(GL_ARRAY_BUFFER_BINDING, &previousBuffer);
    glGenVertexArrays(1, &m_vao);
    glGenBuffers(1, &m_vbo);
    glBindVertexArray(m_vao);
    glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(triangle), triangle, GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(GLfloat), nullptr);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(GLfloat),
                          reinterpret_cast<void *>(3 * sizeof(GLfloat)));
    glBindVertexArray(previousVAO);
    glBindBuffer(GL_ARRAY_BUFFER, previousBuffer);

    glGenFramebuffers(m_framebuffers.size(), m_framebuffers.data());
    glGenTextures(m_textures.size(), m_textures.data());
    resize(w, h);
}

void Bloom::resize(int w, int h) {
    m_width = std::max(1, w);
    m_height = std::max(1, h);
    GLint previousFBO, previousTexture;
    glGetIntegerv(GL_DRAW_FRAMEBUFFER_BINDING, &previousFBO);
    glGetIntegerv(GL_TEXTURE_BINDING_2D, &previousTexture);

    bool complete = true;
    for (std::size_t i = 0; i < m_textures.size(); ++i) {
        glBindTexture(GL_TEXTURE_2D, m_textures[i]);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA16F, m_width, m_height,
                     0, GL_RGBA, GL_FLOAT, nullptr);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glBindFramebuffer(GL_DRAW_FRAMEBUFFER, m_framebuffers[i]);
        glFramebufferTexture2D(GL_DRAW_FRAMEBUFFER, GL_COLOR_ATTACHMENT0,
                               GL_TEXTURE_2D, m_textures[i], 0);
        complete &= glCheckFramebufferStatus(GL_DRAW_FRAMEBUFFER) == GL_FRAMEBUFFER_COMPLETE;
    }
    glBindTexture(GL_TEXTURE_2D, previousTexture);
    glBindFramebuffer(GL_DRAW_FRAMEBUFFER, previousFBO);
    if (!complete) {
        throw std::runtime_error("Bloom framebuffer is incomplete");
    }
}

GLuint Bloom::apply(GLuint inputTexture) {
    if (m_intensity == 0.f || inputTexture == m_textures[2]) return inputTexture;

    GLint previousFBO, viewport[4], previousProgram, previousVAO, activeTexture;
    GLint texture0, texture1;
    glGetIntegerv(GL_DRAW_FRAMEBUFFER_BINDING, &previousFBO);
    glGetIntegerv(GL_VIEWPORT, viewport);
    glGetIntegerv(GL_CURRENT_PROGRAM, &previousProgram);
    glGetIntegerv(GL_VERTEX_ARRAY_BINDING, &previousVAO);
    glGetIntegerv(GL_ACTIVE_TEXTURE, &activeTexture);
    glActiveTexture(GL_TEXTURE1);
    glGetIntegerv(GL_TEXTURE_BINDING_2D, &texture1);
    glActiveTexture(GL_TEXTURE0);
    glGetIntegerv(GL_TEXTURE_BINDING_2D, &texture0);

    glViewport(0, 0, m_width, m_height);
    glBindVertexArray(m_vao);
    glUseProgram(m_brightpass);
    glUniform1f(glGetUniformLocation(m_brightpass, "threshold"), m_threshold);
    draw(m_framebuffers[0], m_brightpass, inputTexture);

    glUseProgram(m_blur);
    const GLint horizontal = glGetUniformLocation(m_blur, "horizontal");
    for (int pass = 0; pass < m_blurPasses; ++pass) {
        glUniform1i(horizontal, GL_TRUE);
        draw(m_framebuffers[1], m_blur, m_textures[0]);
        glUniform1i(horizontal, GL_FALSE);
        draw(m_framebuffers[0], m_blur, m_textures[1]);
    }

    glUseProgram(m_combine);
    glUniform1f(glGetUniformLocation(m_combine, "intensity"), m_intensity);
    glUniform1i(glGetUniformLocation(m_combine, "bloomTexture"), 1);
    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, m_textures[0]);
    glActiveTexture(GL_TEXTURE0);
    draw(m_framebuffers[2], m_combine, inputTexture);

    glBindTexture(GL_TEXTURE_2D, texture0);
    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, texture1);
    glActiveTexture(activeTexture);
    glBindVertexArray(previousVAO);
    glUseProgram(previousProgram);
    glBindFramebuffer(GL_DRAW_FRAMEBUFFER, previousFBO);
    glViewport(viewport[0], viewport[1], viewport[2], viewport[3]);
    return m_textures[2];
}

void Bloom::draw(GLuint framebuffer, GLuint shader, GLuint inputTexture) {
    glBindFramebuffer(GL_DRAW_FRAMEBUFFER, framebuffer);
    glUniform1i(glGetUniformLocation(shader, "myTexture"), 0);
    glBindTexture(GL_TEXTURE_2D, inputTexture);
    glDrawArrays(GL_TRIANGLES, 0, 3);
}

void Bloom::finish() {
    glDeleteFramebuffers(m_framebuffers.size(), m_framebuffers.data());
    glDeleteTextures(m_textures.size(), m_textures.data());
    glDeleteProgram(m_brightpass);
    glDeleteProgram(m_blur);
    glDeleteProgram(m_combine);
    glDeleteVertexArrays(1, &m_vao);
    glDeleteBuffers(1, &m_vbo);
}

void Bloom::setThreshold(float threshold) {
    m_threshold = std::max(0.f, threshold);
}

void Bloom::setIntensity(float intensity) {
    m_intensity = std::max(0.f, intensity);
}
