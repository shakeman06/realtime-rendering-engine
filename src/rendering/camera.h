#pragma once // copied in from ray

#include <glm/glm.hpp>
#include "utils/sceneparser.h"

class Camera {
public:
    Camera() = default;
    Camera(const SceneCameraData &sceneData, int width, int height);

    glm::mat4 getViewMatrix() const;
    glm::mat4 getProjectionMatrix() const;

    // getters
    glm::vec3 getLook() const;
    glm::vec3 getUp() const;

    // moving view
    void translate(glm::vec3 delta);
    void rotate(glm::vec3 axis, float angle);

    // return position
    glm::vec3 getPosition() const;

    // set new dimensions
    void setDimensions(int width, int height);
    void setProjectionMatrix();

private:
    // variables
    int viewWidth;
    int viewHeight;
    float aspect;

    SceneCameraData m_sceneData;

    glm::mat4 viewMatrix;
    glm::mat4 projectionMatrix;

    glm::vec3 pos;

    glm::mat4 calcViewMatrix() const;
    glm::mat4 calcProjectionMatrix() const;
};

