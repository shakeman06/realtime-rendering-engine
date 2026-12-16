#ifndef SHAPEMESH_H
#define SHAPEMESH_H

#include "rendering/meshrenderer.h"
#include "rendering/shapes/shapes.h"
#include "utils/scenedata.h"
#include <map>
#include <memory>

class Shapemesh
{
public:
    void initialize();                          // once, in initializeGL
    void updateParams(int p1, int p2);  // when the tessellation sliders change
    void paint(PrimitiveType type) const;       // per object, every frame
    bool has(PrimitiveType type) const;         // is this type drawable?
    void finish();                              // once, at exit

private:
    std::map<PrimitiveType, std::unique_ptr<shapes>> m_shapes;
    std::map<PrimitiveType, MeshRenderer> m_meshes;
    int p1Old = -1;
    int p2Old = -1;
};

#endif // SHAPEMESH_H