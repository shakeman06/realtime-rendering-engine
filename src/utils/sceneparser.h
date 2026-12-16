#pragma once

#include "utils/scenedata.h"
#include <vector>
#include <string>

struct RenderShapeData {
    ScenePrimitive primitive;
    glm::mat4 ctm;
};

struct RenderData {
    SceneGlobalData globalData;
    SceneCameraData cameraData;

    std::vector<SceneLightData> lights;
    std::vector<RenderShapeData> shapes;
};

class SceneParser {
public:
    static bool parse(std::string filepath, RenderData &renderData);
};
