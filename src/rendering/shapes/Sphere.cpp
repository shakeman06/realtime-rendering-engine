#include "Sphere.h"

Sphere::Sphere() {
    minP1 = 2;
    minP2 = 3;
}

static glm::vec3 findSpherePoint(float r, float phi, float theta) {
    return glm::vec3(r * glm::sin(phi) * glm::cos(theta),
                     r * glm::cos(phi),
                     -r * glm::sin(phi) * glm::sin(theta));
}

void Sphere::makeTile(glm::vec3 topLeft,
                      glm::vec3 topRight,
                      glm::vec3 bottomLeft,
                      glm::vec3 bottomRight) {
    // Same triangle order as the cube tile.
    insertVec3(m_vertexData, topLeft);
    insertVec3(m_vertexData, glm::normalize(topLeft));
    insertVec3(m_vertexData, bottomLeft);
    insertVec3(m_vertexData, glm::normalize(bottomLeft));
    insertVec3(m_vertexData, bottomRight);
    insertVec3(m_vertexData, glm::normalize(bottomRight));

    insertVec3(m_vertexData, topLeft);
    insertVec3(m_vertexData, glm::normalize(topLeft));
    insertVec3(m_vertexData, bottomRight);
    insertVec3(m_vertexData, glm::normalize(bottomRight));
    insertVec3(m_vertexData, topRight);
    insertVec3(m_vertexData, glm::normalize(topRight));
}

void Sphere::makeWedge(float currentTheta, float nextTheta) {
    float phiStep = glm::radians(180.f / m_param1);

    for (int i = 0; i < m_param1; i++) {
        float currPhi = i * phiStep;
        float nextPhi = (i + 1) * phiStep;

        glm::vec3 topLeft = findSpherePoint(m_radius, currPhi, currentTheta);
        glm::vec3 topRight = findSpherePoint(m_radius, currPhi, nextTheta);
        glm::vec3 bottomLeft = findSpherePoint(m_radius, nextPhi, currentTheta);
        glm::vec3 bottomRight = findSpherePoint(m_radius, nextPhi, nextTheta);

        makeTile(topLeft, topRight, bottomLeft, bottomRight);
    }
}

void Sphere::makeSphere() {
    float thetaStep = glm::radians(360.f / m_param2);

    for (int i = 0; i < m_param2; i++) {
        float currentTheta = i * thetaStep;
        float nextTheta    = (i + 1) * thetaStep;
        makeWedge(currentTheta, nextTheta);
    }
}

void Sphere::setVertexData() {
    makeSphere();
}

