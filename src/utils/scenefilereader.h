#pragma once

#include "utils/scenedata.h"

#include <vector>
#include <map>

#include <QJsonDocument>
#include <QJsonObject>

class ScenefileReader {
public:
    ScenefileReader(const std::string &filename);

    ~ScenefileReader();

    bool readJSON();

    SceneGlobalData getGlobalData() const;

    SceneCameraData getCameraData() const;

    SceneNode *getRootNode() const;

private:
    bool parseGlobalData(const QJsonObject &globaldata);
    bool parseCameraData(const QJsonObject &cameradata);
    bool parseTemplateGroups(const QJsonValue &templateGroups);
    bool parseTemplateGroupData(const QJsonObject &templateGroup);
    bool parseGroups(const QJsonValue &groups, SceneNode *parent);
    bool parseGroupData(const QJsonObject &object, SceneNode *node);
    bool parsePrimitive(const QJsonObject &prim, SceneNode *node);
    bool parseLightData(const QJsonObject &lightData, SceneNode *node);

    std::string file_name;

    mutable std::map<std::string, SceneNode *> m_templates;

    SceneGlobalData m_globalData;
    SceneCameraData m_cameraData;

    SceneNode *m_root;
    std::vector<SceneNode *> m_nodes;
};
