#include "Cylinder.h"

Cylinder::Cylinder() {
    minP1 = 1;
    minP2 = 3;
}

void Cylinder::makeCapSlice(float currentTheta, float nextTheta){
    // bottom of cylinder cap

    float y = -0.5f;   // the cap sits at the bottom of the cone

    for (int i = 0; i < m_param1; i++) {
        float innerR = m_radius * i / m_param1;
        float outerR = m_radius * (i + 1) / m_param1;

        // x = r cos(theta), z = -r sin(theta)  (same angle direction as the sphere)
        glm::vec3 innerCurr( innerR * glm::cos(currentTheta), y, -innerR * glm::sin(currentTheta));
        glm::vec3 innerNext( innerR * glm::cos(nextTheta),    y, -innerR * glm::sin(nextTheta));
        glm::vec3 outerCurr( outerR * glm::cos(currentTheta), y, -outerR * glm::sin(currentTheta));
        glm::vec3 outerNext( outerR * glm::cos(nextTheta),    y, -outerR * glm::sin(nextTheta));

        // Seen from BELOW, nextTheta is on the left, so it goes first
        makeCapTile(innerNext, innerCurr,    // topLeft, topRight (inner ring)
                    outerNext, outerCurr);   // bottomLeft, bottomRight (outer ring)
    }

    // top of cylinder cap

    y = 0.5f;   // the cap sits at the bottom of the cone

    for (int i = 0; i < m_param1; i++) {
        float innerR = m_radius * i / m_param1;
        float outerR = m_radius * (i + 1) / m_param1;

        // x = r cos(theta), z = -r sin(theta)  (same angle direction as the sphere)
        glm::vec3 innerCurr(innerR * glm::cos(nextTheta),    y, -innerR * glm::sin(nextTheta));
        glm::vec3 innerNext(innerR * glm::cos(currentTheta), y, -innerR * glm::sin(currentTheta));
        glm::vec3 outerCurr(outerR * glm::cos(nextTheta),    y, -outerR * glm::sin(nextTheta));
        glm::vec3 outerNext(outerR * glm::cos(currentTheta), y, -outerR * glm::sin(currentTheta));

        // Seen from BELOW, nextTheta is on the left, so it goes first
        makeCapTile(innerNext, innerCurr,    // topLeft, topRight (inner ring)
                    outerNext, outerCurr);   // bottomLeft, bottomRight (outer ring)
    }

}

void Cylinder::makeCapTile(glm::vec3 topLeft,
                       glm::vec3 topRight,
                       glm::vec3 bottomLeft,
                       glm::vec3 bottomRight) {

    glm::vec3 normal = glm::normalize(glm::cross(bottomLeft - topLeft,
                                                 bottomRight - topLeft));

    // Triangle 1: topLeft, bottomLeft, bottomRight
    insertVec3(m_vertexData, topLeft);     insertVec3(m_vertexData, normal);
    insertVec3(m_vertexData, bottomLeft);  insertVec3(m_vertexData, normal);
    insertVec3(m_vertexData, bottomRight); insertVec3(m_vertexData, normal);

    // Triangle 2: topLeft, bottomRight, topRight
    insertVec3(m_vertexData, topLeft);     insertVec3(m_vertexData, normal);
    insertVec3(m_vertexData, bottomRight); insertVec3(m_vertexData, normal);
    insertVec3(m_vertexData, topRight);    insertVec3(m_vertexData, normal);
}

void Cylinder::makeSideSlice(float currentTheta, float nextTheta) {
    for (int i = 0; i < m_param1; i++) {
        // Walk from the top (y = 0.5) down to the bottom (y = -0.5)
        float topY    = 0.5f - float(i) / m_param1;
        float bottomY = 0.5f - float(i + 1) / m_param1;

        // Constant radius: same x and z at every height
        glm::vec3 topLeft    (m_radius * glm::cos(currentTheta), topY,    -m_radius * glm::sin(currentTheta));
        glm::vec3 topRight   (m_radius * glm::cos(nextTheta),    topY,    -m_radius * glm::sin(nextTheta));
        glm::vec3 bottomLeft (m_radius * glm::cos(currentTheta), bottomY, -m_radius * glm::sin(currentTheta));
        glm::vec3 bottomRight(m_radius * glm::cos(nextTheta),    bottomY, -m_radius * glm::sin(nextTheta));

        makeSideTile(topLeft, topRight, bottomLeft, bottomRight);
    }
}

void Cylinder::makeSideTile(glm::vec3 topLeft, glm::vec3 topRight,
                         glm::vec3 bottomLeft, glm::vec3 bottomRight) {

    glm::vec3 nTL = glm::normalize(glm::vec3(topLeft.x,     0.f, topLeft.z));
    glm::vec3 nTR = glm::normalize(glm::vec3(topRight.x,    0.f, topRight.z));
    glm::vec3 nBL = glm::normalize(glm::vec3(bottomLeft.x,  0.f, bottomLeft.z));
    glm::vec3 nBR = glm::normalize(glm::vec3(bottomRight.x, 0.f, bottomRight.z));

    insertVec3(m_vertexData, topLeft);     insertVec3(m_vertexData, nTL);
    insertVec3(m_vertexData, bottomLeft);  insertVec3(m_vertexData, nBL);
    insertVec3(m_vertexData, bottomRight); insertVec3(m_vertexData, nBR);

    insertVec3(m_vertexData, topLeft);     insertVec3(m_vertexData, nTL);
    insertVec3(m_vertexData, bottomRight); insertVec3(m_vertexData, nBR);
    insertVec3(m_vertexData, topRight);    insertVec3(m_vertexData, nTR);
}

void Cylinder::makeWedge(float currentTheta, float nextTheta) {
    makeCapSlice(currentTheta, nextTheta);
    makeSideSlice(currentTheta, nextTheta);
}

void Cylinder::setVertexData() {
    float theta = glm::radians(360.0f / m_param2);

    for (int i = 0; i < m_param2; i++) {
        makeWedge(theta * i, theta * i + theta);
    }
}

