#ifndef LSYSTEMPRESET_H
#define LSYSTEMPRESET_H

#include "plants/lsystemoperation.h"
#include "utils/scenedata.h"
#include <map>
#include <string>
#include <vector>

struct LSystemPreset {
    std::string name;

    // symbol -> what the turtle does with it, e.g. "F" -> ForwardDraw (same for every preset)
    inline static const std::map<std::string, LSystemOperation> alphabet = {
        {"F",  LSystemOperation::ForwardDraw},
        {"f",  LSystemOperation::ForwardNoDraw},
        {"+",  LSystemOperation::TurnLeft},
        {"-",  LSystemOperation::TurnRight},
        {"&",  LSystemOperation::PitchDown},
        {"^",  LSystemOperation::PitchUp},
        {"\\", LSystemOperation::RollLeft},
        {"/",  LSystemOperation::RollRight},
        {"|",  LSystemOperation::TurnAround},
        {"[",  LSystemOperation::Push},
        {"]",  LSystemOperation::Pop},
        {"X",  LSystemOperation::None}
    };

    // the starting axiom as a list of symbols
    std::vector<std::string> initiator;
    // rules, way variables can be replaced
    std::map<std::string, std::vector<std::string>> rules;

    float angleDegrees = 25.f;
    float angleJitter = 0.f;
    float lengthJitter = 0.f;

    int iterations = 4;
    int maxIterations = 8;   // most iterations this preset can be pushed to by the slider
    SceneMaterial branchMaterial{};
    SceneMaterial leafMaterial{};
    bool hasLeaves = false;
    bool leavesSpore = false;
    float trunkRadius = 0.015f;
    float branchShrink = 0.8f;
    float leafSize = 0.04f;

    static std::vector<std::string> toSymbols(const std::string &text);
    static SceneMaterial makeMaterial(glm::vec3 ambient, glm::vec3 diffuse, glm::vec3 specular,
                                      float shininess);
    bool isValid(std::string &error) const;
};

#endif // LSYSTEMPRESET_H
