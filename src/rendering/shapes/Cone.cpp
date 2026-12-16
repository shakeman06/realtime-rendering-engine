#include "Cone.h"

Cone::Cone() {
    minP1 = 1;
    minP2 = 3;
}

void Cone::makeCapSlice(float currentTheta, float nextTheta){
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
}

void Cone::makeCapTile(glm::vec3 topLeft,
                       glm::vec3 topRight,
                       glm::vec3 bottomLeft,
                       glm::vec3 bottomRight) {
    glm::vec3 normal(0.f, -1.f, 0.f);

    // Triangle 1: topLeft, bottomLeft, bottomRight
    insertVec3(m_vertexData, topLeft);     insertVec3(m_vertexData, normal);
    insertVec3(m_vertexData, bottomLeft);  insertVec3(m_vertexData, normal);
    insertVec3(m_vertexData, bottomRight); insertVec3(m_vertexData, normal);

    // Triangle 2: topLeft, bottomRight, topRight
    insertVec3(m_vertexData, topLeft);     insertVec3(m_vertexData, normal);
    insertVec3(m_vertexData, bottomRight); insertVec3(m_vertexData, normal);
    insertVec3(m_vertexData, topRight);    insertVec3(m_vertexData, normal);
}

void Cone::makeSlopeSlice(float currentTheta, float nextTheta){
    for (int i = 0; i < m_param1; i++) {
        // Walk from the tip (y = 0.5) down to the base (y = -0.5)
        float topY    = 0.5f - float(i) / m_param1;
        float bottomY = 0.5f - float(i + 1) / m_param1;

        // The radius grows linearly from 0 at the tip to 0.5 at the base
        float topR    = (0.5f - topY) / 2.f;
        float bottomR = (0.5f - bottomY) / 2.f;

        glm::vec3 topLeft    ( topR    * glm::cos(currentTheta), topY,    -topR    * glm::sin(currentTheta));
        glm::vec3 topRight   ( topR    * glm::cos(nextTheta),    topY,    -topR    * glm::sin(nextTheta));
        glm::vec3 bottomLeft ( bottomR * glm::cos(currentTheta), bottomY, -bottomR * glm::sin(currentTheta));
        glm::vec3 bottomRight( bottomR * glm::cos(nextTheta),    bottomY, -bottomR * glm::sin(nextTheta));

        makeSlopeTile(topLeft, topRight, bottomLeft, bottomRight);
    }

}

void Cone::makeSlopeTile(glm::vec3 topLeft, glm::vec3 topRight,
                         glm::vec3 bottomLeft, glm::vec3 bottomRight) {
    glm::vec3 nBL = calcNorm(bottomLeft);
    glm::vec3 nBR = calcNorm(bottomRight);
    glm::vec3 nTL, nTR;

    if (topLeft.y >= 0.5f - 1e-5f) {
        // Top corners are the tip: the formula gives (0,0,0) there, and normalizing
        // that gives NaN. Use the halfway direction between the two lower normals.
        nTL = nTR = glm::normalize(nBL + nBR);
    } else {
        nTL = calcNorm(topLeft);
        nTR = calcNorm(topRight);
    }

    insertVec3(m_vertexData, topLeft);     insertVec3(m_vertexData, nTL);
    insertVec3(m_vertexData, bottomLeft);  insertVec3(m_vertexData, nBL);
    insertVec3(m_vertexData, bottomRight); insertVec3(m_vertexData, nBR);

    insertVec3(m_vertexData, topLeft);     insertVec3(m_vertexData, nTL);
    insertVec3(m_vertexData, bottomRight); insertVec3(m_vertexData, nBR);
    insertVec3(m_vertexData, topRight);    insertVec3(m_vertexData, nTR);
}

void Cone::makeWedge(float currentTheta, float nextTheta) {
    makeCapSlice(currentTheta, nextTheta);
    makeSlopeSlice(currentTheta, nextTheta);
}

void Cone::setVertexData() {
    float theta = glm::radians(360.0f / m_param2);

    for (int i = 0; i < m_param2; i++) {
        makeWedge(theta * i, theta * i + theta);
    }
}

glm::vec3 Cone::calcNorm(glm::vec3& pt) {
    float xNorm = (2 * pt.x);
    float yNorm = -(1.f/4.f) * (2.f * pt.y - 1.f);
    float zNorm = (2 * pt.z);

    return glm::normalize(glm::vec3{ xNorm, yNorm, zNorm });
}