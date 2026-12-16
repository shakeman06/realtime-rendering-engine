#include "rendering/shapemesh.h"
#include "rendering/shapes/Cone.h"
#include "rendering/shapes/Cube.h"
#include "rendering/shapes/Cylinder.h"
#include "rendering/shapes/Sphere.h"

void Shapemesh::finish() {
    for (auto &[type, mesh] : m_meshes) {
        mesh.finish();
    }
}

void Shapemesh::initialize() {
    m_shapes[PrimitiveType::PRIMITIVE_CONE] = std::make_unique<Cone>();
    m_shapes[PrimitiveType::PRIMITIVE_CUBE] = std::make_unique<Cube>();
    m_shapes[PrimitiveType::PRIMITIVE_CYLINDER] = std::make_unique<Cylinder>();
    m_shapes[PrimitiveType::PRIMITIVE_SPHERE] = std::make_unique<Sphere>();

    // go through list and initialize each shape
    // generated with Claude (start)
    for (auto &[type, shape] : m_shapes) {
        m_meshes[type].initialize();
    }
    // gneerated with Claude (end)
}

void Shapemesh::updateParams(int p1, int p2) {
    // check if params changed
    if (p1 == p1Old && p2 == p2Old) return;
    p1Old = p1;
    p2Old = p2;

    // regenerate shapes in list with new params + update VBOs
    for (auto &[type, shape] : m_shapes) {
        shape->updateParams(p1, p2);
        m_meshes[type].upload(shape->generateShape());
    }
}

void Shapemesh::paint(PrimitiveType type) const {
    m_meshes.at(type).paint();
}

bool Shapemesh::has(PrimitiveType type) const {
    if (m_meshes.count(type) > 0) {
        return true;
    }
    else {
        return false;
    }
}


