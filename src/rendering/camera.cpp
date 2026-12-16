#include "rendering/camera.h"
#include "settings.h"

Camera::Camera(const SceneCameraData &sceneData, int width, int height) {
    // set variables from scenedata camera
    viewWidth = width;
    viewHeight = height;
    aspect = (float)viewWidth / (float)viewHeight;
    m_sceneData = sceneData;

    pos = sceneData.pos;

    viewMatrix = calcViewMatrix();
    projectionMatrix = calcProjectionMatrix();
}

glm::mat4 Camera::calcViewMatrix() const {
    glm::vec3 look = m_sceneData.look;
    glm::vec3 up = m_sceneData.up;

    // lab 3 view matrix
    glm::vec3 w = glm::normalize(-look);
    glm::vec3 v = glm::normalize(up - glm::dot(up, w) * w);
    glm::vec3 u = glm::cross(v, w);

    glm::mat4 rotation = glm::mat4(u.x, v.x, w.x, 0,
                                   u.y, v.y, w.y, 0,
                                   u.z, v.z, w.z, 0,
                                   0, 0, 0, 1);

    glm::mat4 translation = glm::mat4(1, 0, 0, 0,
                                      0, 1, 0, 0,
                                      0, 0, 1, 0,
                                      -pos.x, -pos.y, -pos.z, 1);

    glm::mat4 result = rotation * translation;
    return result;
}

glm::mat4 Camera::calcProjectionMatrix() const {
    float near = settings.nearPlane;
    float far = settings.farPlane;

    float thetaH = m_sceneData.heightAngle;
    float thetaW = 2.f * std::atan(aspect * std::tan(thetaH / 2.f));

    float c = -near/far;

    glm::mat4 scaleXYZ = glm::mat4(1.f / (far * std::tan(thetaW / 2.f)), 0, 0, 0,
                                   0, 1.f / (far * std::tan(thetaH / 2.f)), 0, 0,
                                   0, 0, 1.f / far, 0,
                                   0, 0, 0, 1);

    glm::mat4 matPP = glm::mat4(1, 0, 0, 0,
                                0, 1, 0, 0,
                                0, 0, 1.f / (1 + c), -1,
                                0, 0, -c / (1 + c), 0);

    glm::mat4 zMap = glm::mat4(1, 0,  0, 0,
                               0, 1,  0, 0,
                               0, 0, -2, 0,
                               0, 0, -1, 1);

    glm::mat4 result = zMap * matPP * scaleXYZ;
    return result;
}

void Camera::setProjectionMatrix() {
    projectionMatrix = calcProjectionMatrix();
}

glm::mat4 Camera::getViewMatrix() const {
    return viewMatrix;
}

glm::mat4 Camera::getProjectionMatrix() const {
    return projectionMatrix;
}

glm::vec3 Camera::getPosition() const {
    return pos;
}

void Camera::setDimensions(int width, int height) {
    viewWidth = width;
    viewHeight = height;
    aspect = (float)viewWidth / (float)viewHeight;
}

glm::vec3 Camera::getLook() const {
    return glm::normalize(glm::vec3(m_sceneData.look));
}

glm::vec3 Camera::getUp() const {
    return glm::normalize(glm::vec3(m_sceneData.up));
}

void Camera::translate(glm::vec3 delta) {
    pos += delta;
    viewMatrix = calcViewMatrix();
}

// generated with Claude (start)
// Rotation matrix for angle (radians) around a unit-length axis (Rodrigues' formula).
static glm::mat3 rotationMatrix(glm::vec3 axis, float angle) {
    glm::vec3 u = glm::normalize(axis);
    float c = std::cos(angle);
    float s = std::sin(angle);

    // cross-product matrix [u]x, written column by column (glm is column-major)
    glm::mat3 crossU(  0.f,  u.z, -u.y,    // column 0
                     -u.z,  0.f,  u.x,     // column 1
                     u.y, -u.x,  0.f);    // column 2

    return c * glm::mat3(1.f) + s * crossU + (1.f - c) * glm::outerProduct(u, u);
}
// generated with Claude (end)

void Camera::rotate(glm::vec3 axis, float angle) {
    glm::mat3 R = rotationMatrix(axis, angle);

    glm::vec3 look = R * glm::vec3(m_sceneData.look);
    glm::vec3 up = R * glm::vec3(m_sceneData.up);

    m_sceneData.look = glm::vec4(look, 0.f);
    m_sceneData.up = glm::vec4(up, 0.f);

    // recalc matrices
    viewMatrix = calcViewMatrix();
}
