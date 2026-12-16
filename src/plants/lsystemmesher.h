#ifndef LSYSTEMMESHER_H
#define LSYSTEMMESHER_H

#include "plants/lsystempreset.h"
#include "plants/turtle.h"
#include "utils/scenedata.h"
#include <glm/glm.hpp>
#include <vector>

class LSystemMesher {
public:

    static std::vector<RenderShapeData> buildShapes(const std::vector<Segment> &segments,
                                                    const LSystemPreset &preset,
                                                    glm::vec3 basePosition,
                                                    float targetHeight);

private:
    static glm::mat4 branchMatrix(glm::vec3 start, glm::vec3 end, float radius);
    static glm::mat4 leafMatrix(glm::vec3 center, float diameter);
    static RenderShapeData makeShape(PrimitiveType type, const SceneMaterial &material,
                                     const glm::mat4 &ctm);
};

#endif // LSYSTEMMESHER_H
