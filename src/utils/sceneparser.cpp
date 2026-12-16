#include "utils/sceneparser.h"
#include "utils/scenefilereader.h"
#include <glm/gtx/transform.hpp>

#include <chrono>
#include <iostream>

static void traverse(SceneNode* currNode, glm::mat4 ctm, RenderData& renderData);

bool SceneParser::parse(std::string filepath, RenderData &renderData) {
    ScenefileReader fileReader = ScenefileReader(filepath);
    bool success = fileReader.readJSON();
    if (!success) {
        return false;
    }

    renderData.globalData = fileReader.getGlobalData();
    renderData.cameraData = fileReader.getCameraData();

    SceneNode* root = fileReader.getRootNode();
    renderData.shapes.clear();
    renderData.lights.clear();

    glm::mat4 ctm(1.0f);

    traverse(root, ctm, renderData);

    return true;
}

void traverse(SceneNode* currNode, glm::mat4 ctm, RenderData& renderData) {
    // base case
    if (currNode == NULL) {
        return;
    }

    // create copy of CTM for each object
    glm::mat4 currCTM = ctm;

    // add transformations
    glm::mat4 change;

    for (SceneTransformation* t : currNode->transformations) {
        if (t->type == TransformationType::TRANSFORMATION_TRANSLATE) {
            change = glm::translate(t->translate);
        }
        if (t->type == TransformationType::TRANSFORMATION_SCALE) {
            change = glm::scale(t->scale);
        }
        if (t->type == TransformationType::TRANSFORMATION_ROTATE) {
            change = glm::rotate(t->angle, t->rotate);
        }
        if (t->type == TransformationType::TRANSFORMATION_MATRIX) {
            change = t->matrix;
        }

        currCTM = currCTM * change;
    }

    for (ScenePrimitive* p : currNode->primitives) {
        RenderShapeData shape;
        shape.primitive = *p;
        shape.ctm = currCTM;
        renderData.shapes.insert(renderData.shapes.end(), shape);
    }
    // create RSD with primitive and its ctm, then append to renderdata.shapes
    for (SceneLight* l : currNode->lights) {
        SceneLightData light;

        // setup fields
        light.id       = l->id;
        light.type     = l->type;
        light.color    = l->color;
        light.function = l->function;
        light.penumbra = l->penumbra;
        light.angle    = l->angle;
        light.width    = l->width;
        light.height   = l->height;

        light.pos = currCTM * glm::vec4(0.f, 0.f, 0.f, 1.f);
        light.dir = currCTM * glm::vec4(glm::vec3(l->dir), 0.0f);
        // append to renderdata
        renderData.lights.insert(renderData.lights.end(), light);
    }

    // continue down each path
    for (SceneNode* child : currNode->children) {
        traverse(child, currCTM, renderData);
    }
}
