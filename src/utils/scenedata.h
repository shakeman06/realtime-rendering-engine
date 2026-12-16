#pragma once

#include <vector>
#include <string>

#include <glm/glm.hpp>

enum class LightType {
    LIGHT_POINT,
    LIGHT_DIRECTIONAL,
    LIGHT_SPOT,
};

enum class PrimitiveType {
    PRIMITIVE_CUBE,
    PRIMITIVE_CONE,
    PRIMITIVE_CYLINDER,
    PRIMITIVE_SPHERE,
    PRIMITIVE_MESH,
    PRIMITIVE_LSYSTEM
};

enum class TransformationType {
    TRANSFORMATION_TRANSLATE,
    TRANSFORMATION_SCALE,
    TRANSFORMATION_ROTATE,
    TRANSFORMATION_MATRIX
};

using SceneColor = glm::vec4;

struct SceneGlobalData {
    float ka;
    float kd;
    float ks;
    float kt;
    bool useHDRLighting;
    glm::vec3 backgroundColor = glm::vec3(0.f); // optional, 0-1 rgb
};

struct SceneLight {
    int id;
    LightType type;

    SceneColor color;
    glm::vec3 function;
    glm::vec4 dir;

    float penumbra;
    float angle;

    float width, height;
};

struct SceneLightData {
    int id;
    LightType type;

    SceneColor color;
    glm::vec3 function;

    glm::vec4 pos;
    glm::vec4 dir;

    float penumbra;
    float angle;

    float width, height;
};

struct SceneCameraData {
    glm::vec4 pos;
    glm::vec4 look;
    glm::vec4 up;

    float heightAngle;

    float aperture;
    float focalLength;
};

struct SceneFileMap {
    SceneFileMap() : isUsed(false) {}

    bool isUsed;
    std::string filename;

    float repeatU;
    float repeatV;

    void clear()
    {
        isUsed = false;
        repeatU = 0.0f;
        repeatV = 0.0f;
        filename = std::string();
    }
};

struct SceneMaterial {
    SceneColor cAmbient;
    SceneColor cDiffuse;
    SceneColor cSpecular;
    float shininess;

    SceneColor cReflective;

    SceneColor cTransparent;
    float ior;

    SceneFileMap textureMap;
    float blend;

    SceneColor cEmissive; // Glow added after lighting; values above 1 feed bloom
    SceneFileMap bumpMap;

    void clear()
    {
        cAmbient = glm::vec4(0);
        cDiffuse = glm::vec4(0);
        cSpecular = glm::vec4(0);
        shininess = 0;

        cReflective = glm::vec4(0);

        cTransparent = glm::vec4(0);
        ior = 0;

        textureMap.clear();
        blend = 0;

        cEmissive = glm::vec4(0);
        bumpMap.clear();
    }
};

struct ScenePrimitive {
    PrimitiveType type;
    SceneMaterial material;
    std::string meshfile;
    std::string lsystem; // used for l systems
    bool isEmitter = false;
};

struct SceneTransformation {
    TransformationType type;

    glm::vec3 translate;
    glm::vec3 scale;
    glm::vec3 rotate;
    float angle;
    glm::mat4 matrix;
};

struct SceneNode {
    std::vector<SceneTransformation*> transformations;
    std::vector<ScenePrimitive*> primitives;
    std::vector<SceneLight*> lights;
    std::vector<SceneNode*> children;
};
