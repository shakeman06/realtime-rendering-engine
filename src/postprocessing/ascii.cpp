#include "postprocessing/ascii.h"
#include "rendering/shaderloader.h"
#include "settings.h"

#include <QImage>
#include <QString>

void ASCII::initialize(){
    m_ascii_shader = ShaderLoader::createShaderProgram(":/shaders/texture.vert", ":/shaders/ascii.frag");

    QString atlas_filepath = QString(":/textures/ascii_atlas.png");

    QImage atlas_image = QImage(atlas_filepath);

    // Set cell size for upsampling
    m_cellSize = 8.f;

    atlas_image = atlas_image.convertToFormat(QImage::Format_RGBA8888).mirrored();

    glGenTextures(1, &m_ascii_atlas);

    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, m_ascii_atlas);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, atlas_image.width(), atlas_image.height(), 0, GL_RGBA, GL_UNSIGNED_BYTE, atlas_image.bits());
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glBindTexture(GL_TEXTURE_2D, 0);
    glActiveTexture(GL_TEXTURE0);

    glUseProgram(m_ascii_shader);
    GLint asciiLoc = glGetUniformLocation(m_ascii_shader, "asciiAtlas");
    glUniform1i(asciiLoc, 1);
    glUseProgram(0);
}

void ASCII::bind(int width, int height){
    GLint ssLoc = glGetUniformLocation(m_ascii_shader, "screenSize");
    glUniform2f(ssLoc, width, height);

    m_cellSize = settings.asciiCellSize;
    GLint csLoc = glGetUniformLocation(m_ascii_shader, "cellSize");
    glUniform2f(csLoc, m_cellSize, m_cellSize);
    glUniform1i(glGetUniformLocation(m_ascii_shader, "monochrome"), !settings.asciiColor);
    glUniform1f(glGetUniformLocation(m_ascii_shader, "contrast"), settings.asciiContrast);
    glUniform1i(glGetUniformLocation(m_ascii_shader, "maxGlyph"), settings.asciiMaxGlyph);

    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, m_ascii_atlas);
}

void ASCII::unbind(){
    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, 0);
    glActiveTexture(GL_TEXTURE0);
}

void ASCII::finish(){
    glDeleteProgram(m_ascii_shader);
    glDeleteTextures(1, &m_ascii_atlas);
}

GLuint ASCII::getShader() const {
    return m_ascii_shader;
}