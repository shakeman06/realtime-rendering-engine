#define TINYOBJLOADER_IMPLEMENTATION
#include "tinyobjloader/tiny_obj_loader.h"
#include "utils/meshloader.h"

#include <algorithm>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <map>
#include <set>
#include <sstream>

#include <QFileInfo>

// Reads each .mtl next to the .obj and remembers which keys every material sets,
// so a value the .mtl leaves out falls back to the scene material instead of black
class MtlReader : public tinyobj::MaterialReader {
public:
    explicit MtlReader(std::string baseDir) : m_baseDir(std::move(baseDir)) {}

    bool operator()(const std::string &matId, std::vector<tinyobj::material_t> *materials,
                    std::map<std::string, int> *matMap, std::string *warn, std::string *err) override {
        std::ifstream file(QFileInfo(QString::fromStdString(m_baseDir + matId)).filesystemFilePath());
        if (!file) {
            if (warn) *warn += "material file \"" + matId + "\" not found\n";
            return false;
        }
        std::stringstream text;
        text << file.rdbuf();

        std::istringstream mtl(text.str());
        tinyobj::LoadMtl(matMap, materials, &mtl, warn, err);

        std::istringstream lines(text.str());
        std::string line, current;
        while (std::getline(lines, line)) {
            std::istringstream in(line);
            std::string key;
            in >> key;
            if (key == "newmtl") {
                std::getline(in >> std::ws, current);
                current.erase(current.find_last_not_of(" \t\r") + 1);
            } else if (!key.empty() && key[0] != '#') {
                keys[current].insert(key);
            }
        }
        return true;
    }

    std::map<std::string, std::set<std::string>> keys;

private:
    std::string m_baseDir;
};

struct Corner {
    int v;              // position index
    glm::vec3 n;
    bool hasNormal;
};

struct Triangle {
    Corner c[3];
    int material;
    unsigned int smoothingGroup;
};

std::vector<MeshPart> loadMeshParts(const std::string &path) {
    std::ifstream objFile(QFileInfo(QString::fromStdString(path)).filesystemFilePath());
    if (!objFile) {
        std::cerr << "Mesh error: cannot open \"" << path << "\"" << std::endl;
        return {};
    }

    tinyobj::attrib_t attrib;
    std::vector<tinyobj::shape_t> shapes;
    std::vector<tinyobj::material_t> mats;
    std::string warn, err;

    // the .mtl sits next to the .obj
    std::string baseDir = path.substr(0, path.find_last_of("/\\") + 1);
    MtlReader mtlReader(baseDir);

    // triangulate = true: quads and larger faces are split into triangles
    bool passed = tinyobj::LoadObj(&attrib, &shapes, &mats, &warn, &err, &objFile, &mtlReader, true);
    if (!warn.empty()) std::cerr << "Mesh warning in \"" << path << "\": " << warn;
    if (!err.empty()) std::cerr << "Mesh error in \"" << path << "\": " << err;
    if (!passed) {
        std::cerr << "Mesh error: could not read \"" << path << "\", skipping it" << std::endl;
        return {};
    }

    const int numPositions = int(attrib.vertices.size() / 3);
    const int numNormals = int(attrib.normals.size() / 3);
    auto position = [&](int i) {
        return glm::vec3(attrib.vertices[3 * i], attrib.vertices[3 * i + 1], attrib.vertices[3 * i + 2]);
    };

    // part 1: collect triangles, dropping any that point outside the file's vertex list
    std::vector<Triangle> tris;
    std::size_t skipped = 0;
    for (const auto &shape : shapes) {
        std::size_t offset = 0;
        for (std::size_t f = 0; f < shape.mesh.num_face_vertices.size(); f++) {
            const std::size_t count = shape.mesh.num_face_vertices[f];
            if (count != 3 || offset + 3 > shape.mesh.indices.size()) {
                skipped++;
                offset += count;
                continue;
            }

            Triangle t;
            t.material = f < shape.mesh.material_ids.size() ? shape.mesh.material_ids[f] : -1;
            t.smoothingGroup = f < shape.mesh.smoothing_group_ids.size() ? shape.mesh.smoothing_group_ids[f] : 0;
            bool ok = true;
            for (int k = 0; k < 3; k++) {
                const tinyobj::index_t &index = shape.mesh.indices[offset + k];
                Corner &c = t.c[k];
                c.v = index.vertex_index;
                if (c.v < 0 || c.v >= numPositions) { ok = false; break; }
                glm::vec3 p = position(c.v);
                if (!std::isfinite(p.x) || !std::isfinite(p.y) || !std::isfinite(p.z)) { ok = false; break; }

                int n = index.normal_index;
                c.hasNormal = n >= 0 && n < numNormals;
                if (c.hasNormal) {
                    c.n = glm::vec3(attrib.normals[3 * n], attrib.normals[3 * n + 1], attrib.normals[3 * n + 2]);
                    c.hasNormal = std::isfinite(c.n.x) && std::isfinite(c.n.y) && std::isfinite(c.n.z)
                                  && glm::length(c.n) > 0.f;
                }
            }
            offset += count;
            if (ok) tris.push_back(t);
            else skipped++;
        }
    }
    if (skipped > 0) {
        std::cerr << "Mesh warning in \"" << path << "\": skipped " << skipped
                  << " face(s) with missing or out-of-range vertex indices" << std::endl;
    }
    if (tris.empty()) {
        std::cerr << "Mesh error: \"" << path << "\" has no usable triangles, skipping it" << std::endl;
        return {};
    }

    // part 2: normals the file left out. Faces in a smoothing group ("s 1") share an
    // angle-weighted average per vertex; faces outside one ("s off" or no "s") stay flat.
    auto safeNormalize = [](glm::vec3 n) {
        float len = glm::length(n);
        return len > 0.f ? n / len : glm::vec3(0.f, 1.f, 0.f);
    };
    auto faceNormal = [&](const Triangle &t) {
        glm::vec3 p0 = position(t.c[0].v), p1 = position(t.c[1].v), p2 = position(t.c[2].v);
        return glm::cross(p1 - p0, p2 - p0);
    };
    std::map<std::pair<int, unsigned int>, glm::vec3> smoothSum;
    for (const Triangle &t : tris) {
        if (t.smoothingGroup == 0) continue;
        if (t.c[0].hasNormal && t.c[1].hasNormal && t.c[2].hasNormal) continue;
        glm::vec3 fn = faceNormal(t);
        if (glm::length(fn) == 0.f) continue;
        fn = glm::normalize(fn);
        for (int k = 0; k < 3; k++) {
            glm::vec3 e1 = position(t.c[(k + 1) % 3].v) - position(t.c[k].v);
            glm::vec3 e2 = position(t.c[(k + 2) % 3].v) - position(t.c[k].v);
            if (glm::length(e1) == 0.f || glm::length(e2) == 0.f) continue;
            float angle = std::acos(std::clamp(glm::dot(glm::normalize(e1), glm::normalize(e2)), -1.f, 1.f));
            smoothSum[{t.c[k].v, t.smoothingGroup}] += angle * fn;
        }
    }

    std::vector<float> out;
    std::vector<int> faceMat;   // material id of each face
    out.reserve(tris.size() * 18);
    faceMat.reserve(tris.size());
    for (const Triangle &t : tris) {
        faceMat.push_back(t.material);
        glm::vec3 flat(0.f);
        bool flatDone = false;
        for (const Corner &c : t.c) {
            glm::vec3 n = c.n;
            if (!c.hasNormal) {
                if (t.smoothingGroup != 0) {
                    n = safeNormalize(smoothSum[{c.v, t.smoothingGroup}]);
                } else {
                    if (!flatDone) { flat = safeNormalize(faceNormal(t)); flatDone = true; }
                    n = flat;
                }
            }
            glm::vec3 p = position(c.v);
            out.insert(out.end(), {p.x, p.y, p.z, n.x, n.y, n.z});
        }
    }

    // part 3: center and scale to a unit cube
    if (out.empty()) return {};

    // generated with Claude (start)
    float lo[3] = {out[0], out[1], out[2]};
    float hi[3] = {out[0], out[1], out[2]};
    for (size_t i = 0; i < out.size(); i += 6) {
        for (int a = 0; a < 3; a++) {
            lo[a] = std::min(lo[a], out[i + a]);
            hi[a] = std::max(hi[a], out[i + a]);
        }
    }

    float maxExtent = std::max(hi[0] - lo[0], std::max(hi[1] - lo[1], hi[2] - lo[2]));
    float s = maxExtent > 0.f ? 1.f / maxExtent : 1.f;

    for (size_t i = 0; i < out.size(); i += 6) {
        for (int a = 0; a < 3; a++) {
            out[i + a] = (out[i + a] - (lo[a] + hi[a]) * 0.5f) * s;
        }
    }
    // generated with Claude (end)

    // split by material (18 floats per face)
    std::map<int, MeshPart> byMat;
    for (size_t f = 0; f < faceMat.size(); f++) {
        MeshPart &p = byMat[faceMat[f]];
        p.data.insert(p.data.end(), out.begin() + 18 * f, out.begin() + 18 * (f + 1));
    }
    std::vector<MeshPart> parts;
    for (auto &[id, p] : byMat) {
        if (id >= 0 && id < (int)mats.size()) {   // use the .mtl colors it actually sets
            const std::set<std::string> &keys = mtlReader.keys[mats[id].name];
            p.hasKd = keys.count("Kd") > 0;
            p.hasKs = keys.count("Ks") > 0;
            p.hasNs = keys.count("Ns") > 0;
            p.kd = glm::vec3(mats[id].diffuse[0], mats[id].diffuse[1], mats[id].diffuse[2]);
            p.ks = glm::vec3(mats[id].specular[0], mats[id].specular[1], mats[id].specular[2]);
            p.ns = std::clamp(mats[id].shininess, 1.f, 64.f);   // Ns can be up to 1000
        }
        parts.push_back(std::move(p));
    }
    return parts;
}
