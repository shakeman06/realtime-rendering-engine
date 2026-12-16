#pragma once

#include <vector>
#include <string>
#include <glm/glm.hpp>

// One piece of an OBJ that shares a material
struct MeshPart {
    std::vector<float> data;    // position + normal per vertex, 3 vertices per triangle
    bool hasKd = false, hasKs = false, hasNs = false;   // which values the .mtl actually set
    glm::vec3 kd{0.f}, ks{0.f};
    float ns = 10.f;
};

// Loads OBJ, split by material. Returns nothing (and prints why) if the file can't be used.
std::vector<MeshPart> loadMeshParts(const std::string &path);
