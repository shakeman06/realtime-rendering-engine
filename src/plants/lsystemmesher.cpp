#include "plants/lsystemmesher.h"
#include <algorithm>
#include <cmath>

/**
 * @brief build hsape siwthin given parameters
 * @param segments
 * @param preset
 * @param basePosition
 * @param targetHeight
 * @return
 */
std::vector<RenderShapeData> LSystemMesher::buildShapes(const std::vector<Segment> &segments,
                                                        const LSystemPreset &preset,
                                                        glm::vec3 basePosition,
                                                        float targetHeight) {
    std::vector<RenderShapeData> shapes;
    if (segments.empty()) return shapes;

    // generated with Claude (start)
    // forces tree to stay within specific dimensions
    glm::vec3 lo(INFINITY), hi(-INFINITY);
    for (const Segment &s : segments) {
        lo = glm::min(lo, glm::min(s.start, s.end));
        hi = glm::max(hi, glm::max(s.start, s.end));
    }
    float extent = std::max({hi.x - lo.x, hi.y - lo.y, hi.z - lo.z});
    float scale = (extent > 0.f) ? targetHeight / extent : 1.f;
    // generated with Claude (end)

    // finding in world space
    glm::vec3 plantRoot((lo.x + hi.x) * 0.5f, lo.y, (lo.z + hi.z) * 0.5f);
    auto worldRoot = [&](glm::vec3 p) { return basePosition + (p - plantRoot) * scale; };

    shapes.reserve(segments.size() * (preset.hasLeaves ? 2 : 1));

    // add cylinders and leaves to segments/tips and shape map
    for (const Segment &s : segments) {
        glm::vec3 start = worldRoot(s.start);
        glm::vec3 end = worldRoot(s.end);
        if (glm::length(end - start) < 1e-6f) continue; // generated with Claude

        float radius = s.radius * preset.trunkRadius * targetHeight;
        shapes.push_back(makeShape(PrimitiveType::PRIMITIVE_CYLINDER, preset.branchMaterial,
                                   branchMatrix(start, end, radius)));

        if (preset.hasLeaves && s.isTip) {
            shapes.push_back(makeShape(PrimitiveType::PRIMITIVE_SPHERE, preset.leafMaterial,
                                       leafMatrix(end, preset.leafSize * targetHeight)));

        }
    }

    return shapes;
}

/**
 * @brief find matrix for each branch to map to l system 'branch'
 * @param start
 * @param end
 * @param radius
 * @return
 */
glm::mat4 LSystemMesher::branchMatrix(glm::vec3 start, glm::vec3 end, float radius) {
    glm::vec3 branchDir = end - start;
    float length = glm::length(branchDir);
    glm::vec3 Y = branchDir / length;

    // generated with Claude (start)
    glm::vec3 helper = (std::fabs(Y.y) < 0.99f) ? glm::vec3(0.f, 1.f, 0.f) : glm::vec3(1.f, 0.f, 0.f);
    glm::vec3 X = glm::normalize(glm::cross(Y, helper));
    glm::vec3 Z = glm::cross(X, Y);
    // generated with Claude (end)
    
    glm::mat4 rotate(X.x, X.y, X.z, 0.f,
                     Y.x, Y.y, Y.z, 0.f,
                     Z.x, Z.y, Z.z, 0.f,
                     0.f, 0.f, 0.f, 1.f);

    glm::mat4 scale(2.f * radius, 0.f, 0.f, 0.f,
                    0.f, length, 0.f, 0.f,
                    0.f, 0.f, 2.f * radius, 0.f,
                    0.f, 0.f, 0.f, 1.f);

    glm::vec3 mid = (start + end) * 0.5f;
    glm::mat4 transform(1.f, 0.f, 0.f, 0.f,
                        0.f, 1.f, 0.f, 0.f,
                        0.f, 0.f, 1.f, 0.f,
                        mid.x, mid.y, mid.z, 1.f);

    return transform * rotate * scale;
}

/**
 * @brief find matrix for leaves
 * @param center
 * @param diameter
 * @return
 */
glm::mat4 LSystemMesher::leafMatrix(glm::vec3 center, float diameter) {
    glm::mat4 m(1.f);
    m[0][0] = diameter;
    m[1][1] = diameter;
    m[2][2] = diameter;
    m[3] = glm::vec4(center, 1.f);
    return m;
}

/**
 * @brief create shape object
 * @param type
 * @param material
 * @param ctm
 * @return
 */
RenderShapeData LSystemMesher::makeShape(PrimitiveType type, const SceneMaterial &material,
                                         const glm::mat4 &ctm) {
    RenderShapeData shape;
    shape.primitive.type = type;
    shape.primitive.material = material;
    shape.ctm = ctm;
    return shape;
}
