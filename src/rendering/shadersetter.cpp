#include "rendering/shadersetter.h"
#include <algorithm>
#include <string>

void ShaderSetter::setCamera(GLuint shader, const glm::mat4 &view,
                               const glm::mat4 &proj, glm::vec3 camPos) {
    glUniformMatrix4fv(getLoc(shader, "viewMatrix"), 1, GL_FALSE, &view[0][0]);
    glUniformMatrix4fv(getLoc(shader, "projMatrix"), 1, GL_FALSE, &proj[0][0]);
    setVec3(shader, "camPos", camPos);
}

void ShaderSetter::setGlobals(GLuint shader, const SceneGlobalData &g) {
    glUniform1f(getLoc(shader, "k_a"), g.ka);
    glUniform1f(getLoc(shader, "k_d"), g.kd);
    glUniform1f(getLoc(shader, "k_s"), g.ks);
}

void ShaderSetter::setLights(GLuint shader, const std::vector<SceneLightData> &lights) {
    int numLights = std::min((int)lights.size(), 8);
    glUniform1i(getLoc(shader, "numLights"), numLights);

    for (int i = 0; i < numLights; i++) {
        const SceneLightData &l = lights[i];
        std::string base = "lights[" + std::to_string(i) + "].";

        int type = 0;
        switch (l.type) {
        case LightType::LIGHT_POINT:       type = 0; break;
        case LightType::LIGHT_DIRECTIONAL: type = 1; break;
        case LightType::LIGHT_SPOT:        type = 2; break;
        }

        glUniform1i(getLoc(shader, base + "type"), type);
        setVec3(shader, base + "color", glm::vec3(l.color));
        setVec3(shader, base + "pos",   glm::vec3(l.pos));
        setVec3(shader, base + "dir",   glm::vec3(l.dir));
        setVec3(shader, base + "att",   l.function);
        glUniform1f(getLoc(shader, base + "angle"),    l.angle);
        glUniform1f(getLoc(shader, base + "penumbra"), l.penumbra);
    }
}

void ShaderSetter::setObject(GLuint shader, const glm::mat4 &model, const SceneMaterial &mat) {
    glUniformMatrix4fv(getLoc(shader, "modelMatrix"), 1, GL_FALSE, &model[0][0]);
    setVec3(shader, "cAmbient",  glm::vec3(mat.cAmbient));
    setVec3(shader, "cDiffuse",  glm::vec3(mat.cDiffuse));
    setVec3(shader, "cSpecular", glm::vec3(mat.cSpecular));
    setVec3(shader, "cEmissive", glm::vec3(mat.cEmissive));
    glUniform1f(getLoc(shader, "shininess"), mat.shininess);
}

void ShaderSetter::setVec3(GLuint shader, const std::string &name, glm::vec3 v) {
    glUniform3fv(getLoc(shader, name), 1, &v[0]);
}

GLint ShaderSetter::getLoc(GLuint shader, const std::string &name) {
    return glGetUniformLocation(shader, name.c_str());
}