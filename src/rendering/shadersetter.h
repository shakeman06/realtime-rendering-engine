#ifndef SHADERSETTER_H
#define SHADERSETTER_H

// generated with Claude (start)
#pragma once
#include <GL/glew.h>
#include <vector>
#include <glm/glm.hpp>
#include "utils/scenedata.h"

class ShaderSetter {
public:
    static void setCamera(GLuint shader, const glm::mat4 &view, const glm::mat4 &proj, glm::vec3 camPos);
    static void setGlobals(GLuint shader, const SceneGlobalData &global);
    static void setLights(GLuint shader, const std::vector<SceneLightData> &lights);
    static void setObject(GLuint shader, const glm::mat4 &model, const SceneMaterial &material);
protected:
private:
    static void setVec3(GLuint shader, const std::string &name, glm::vec3 v);
    static GLint getLoc(GLuint shader, const std::string &name);
};

// generated with Claude (end)

#endif // SHADERSETTER_H
