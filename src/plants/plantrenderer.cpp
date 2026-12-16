#include "plants/plantrenderer.h"
#include "rendering/shadersetter.h"
#include "rendering/shapes/Cylinder.h"
#include "rendering/shapes/Sphere.h"

// tesselaiton params for l systems
static const int BRANCH_PARAM1 = 1;
static const int BRANCH_PARAM2 = 8;
static const int LEAF_PARAM1 = 4;
static const int LEAF_PARAM2 = 6;

void PlantRenderer::initialize() {
    m_branches.initialize();
    m_leaves.initialize();
}

/**
 * @brief bake one tree into a mesh, drawn once for every placement
 * @param shapes
 * @param placements
 */
void PlantRenderer::bake(const std::vector<RenderShapeData> &shapes, const std::vector<glm::mat4> &placements) {
    Cylinder cylinder;
    cylinder.updateParams(BRANCH_PARAM1, BRANCH_PARAM2);
    Sphere sphere;
    sphere.updateParams(LEAF_PARAM1, LEAF_PARAM2);

    // vertex lists, baked in plant space (placement happens per instance)
    const glm::mat4 identity(1.f);
    std::vector<float> branchData = bakeShapes(shapes, PrimitiveType::PRIMITIVE_CYLINDER,
                                               cylinder.generateShape(), identity);
    std::vector<float> leafData = bakeShapes(shapes, PrimitiveType::PRIMITIVE_SPHERE,
                                             sphere.generateShape(), identity);

    m_hasBranches = !branchData.empty();
    m_hasLeaves = !leafData.empty();
    m_branches.upload(branchData);
    m_leaves.upload(leafData);

    // attach placements to each mesh
    m_branchInstances.initializeInstances(m_branches.vao(), placements);
    m_leafInstances.initializeInstances(m_leaves.vao(), placements);

    // apply materials based on branch or leaf
    for (const RenderShapeData &shape : shapes) {
        if (shape.primitive.type == PrimitiveType::PRIMITIVE_CYLINDER) {
            m_branchMaterial = shape.primitive.material;
            break;
        }
    }
    for (const RenderShapeData &shape : shapes) {
        if (shape.primitive.type == PrimitiveType::PRIMITIVE_SPHERE) {
            m_leafMaterial = shape.primitive.material;
            break;
        }
    }
}

void PlantRenderer::paint(GLuint shader) const {
    const glm::mat4 identity(1.f);

    if (m_hasBranches) {
        ShaderSetter::setObject(shader, identity, m_branchMaterial);
        m_branchInstances.paintInstances(m_branches.vao(), m_branches.vertexCount());
    }
    if (m_hasLeaves) {
        ShaderSetter::setObject(shader, identity, m_leafMaterial);
        m_leafInstances.paintInstances(m_leaves.vao(), m_leaves.vertexCount());
    }
}

void PlantRenderer::finish() {
    m_branches.finish();
    m_leaves.finish();
    m_branchInstances.finish();
    m_leafInstances.finish();
}

/**
 * @brief same as proj 5, turns every mesh into vertex list for vbo
 * @param shapes
 * @param type
 * @param unitMesh
 * @param objCtm
 * @return
 */
std::vector<float> PlantRenderer::bakeShapes(const std::vector<RenderShapeData> &shapes,
                                             PrimitiveType type,
                                             const std::vector<float> &unitMesh, const glm::mat4 &objCtm) {
    std::vector<float> out;

    // for each shape in scene
    for (const RenderShapeData &shape : shapes) {
        if (shape.primitive.type != type) continue;

        glm::mat4 ctm = objCtm * shape.ctm;
        glm::mat3 normalMatrix = glm::inverse(glm::transpose(glm::mat3(ctm)));

        for (std::size_t i = 0; i + 5 < unitMesh.size(); i += 6) {

            glm::vec4 p = ctm * glm::vec4(unitMesh[i], unitMesh[i + 1], unitMesh[i + 2], 1.f);
            glm::vec3 n = glm::normalize(normalMatrix *
                                         glm::vec3(unitMesh[i + 3], unitMesh[i + 4], unitMesh[i + 5]));

            out.insert(out.end(), {p.x, p.y, p.z, n.x, n.y, n.z});
        }
    }
    return out;
}
