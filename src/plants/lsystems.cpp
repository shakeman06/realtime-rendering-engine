#include "plants/lsystems.h"
#include <iostream>

// generated with Claude (start)
static float randRange(float min, float max) {
    return min + (max - min) * (rand() / (float)RAND_MAX);
}
// generated with Claude (end)

const LSystemPreset &LSystems::get(LSystemType type) {
    // built once, on first use
    static const LSystemPreset fanCoral = buildFanCoral();
    static const LSystemPreset tree = buildTree();
    static const LSystemPreset treeSpore = buildSporeTree();
    static const LSystemPreset bush = buildBush();
    static const LSystemPreset frond = buildFrond();

    switch (type) {
        case LSystemType::FanCoral:
            return fanCoral;
        case LSystemType::Tree:
            return tree;
        case LSystemType::TreeSpore:
            return treeSpore;
        case LSystemType::Bush:
            return bush;
        case LSystemType::Frond:
            return frond;
        }
    return tree;
}

/**
 * @brief LSystems::buildFanCoral
 * @return
 */
LSystemPreset LSystems::buildFanCoral() {
    LSystemPreset preset;
    preset.name = "Fan coral";

    preset.initiator = LSystemPreset::toSymbols("FFX");          // short stalk, then the growing tip
    preset.rules["X"] = LSystemPreset::toSymbols("F[+X][-X]");

    preset.angleDegrees = 15.f;   // small fork angle keeps the fan dense and mostly upright
    preset.iterations = 9;
    preset.angleJitter = 7.f;
    preset.lengthJitter = .2f;

    // coral orange, no leaves, thin branches
    preset.branchMaterial = LSystemPreset::makeMaterial({242, 162, 115},
                                                        {230, 52, 82},
                                                        {255, 85, 85}, 20.f);
    preset.hasLeaves = false;
    preset.trunkRadius = 0.02f;

    std::string error;
    if (!preset.isValid(error)) std::cerr << "Invalid L-system preset: " << error << std::endl;
    return preset;
}

/**
 * @brief LSystems::buildTree
 * @return
 */
LSystemPreset LSystems::buildTree() {
    LSystemPreset preset;
    preset.name = "Tree";

    preset.initiator = LSystemPreset::toSymbols("FFX");
    preset.rules["X"] = LSystemPreset::toSymbols("F[&X]/////[&X]///////[&X]");

    preset.angleDegrees = 25.f;
    preset.iterations = 6;
    preset.angleJitter = 20.f;
    preset.lengthJitter = .5f;

    preset.branchMaterial = LSystemPreset::makeMaterial({125, 77, 7},
                                                        {107, 97, 67},
                                                        {110, 79, 0}, 5.f);

    preset.leafMaterial = LSystemPreset::makeMaterial({0.05f, 0.15f, 0.05f},
                                                      {0.25f, 0.65f, 0.2f},
                                                      {0.2f, 0.3f, 0.2f}, 15.f);
    preset.hasLeaves = true;
    preset.trunkRadius = 0.04f;

    std::string error;
    if (!preset.isValid(error)) std::cerr << "Invalid L-system preset: " << error << std::endl;
    return preset;
}

/**
 * @brief same as tree but with emitter tips
 * @return
 */
LSystemPreset LSystems::buildSporeTree() {
    LSystemPreset preset;
    preset.name = "SporeTree";

    preset.initiator = LSystemPreset::toSymbols("FFX");
    preset.rules["X"] = LSystemPreset::toSymbols("F[&X]/////[&X]///////[&X]");

    preset.angleDegrees = 25.f;
    preset.iterations = 6;
    preset.angleJitter = 20.f;
    preset.lengthJitter = .5f;

    preset.branchMaterial = LSystemPreset::makeMaterial({125, 77, 7},
                                                        {107, 97, 67},
                                                        {110, 79, 0}, 5.f);

    preset.leafMaterial = LSystemPreset::makeMaterial({23, 48, 59},
                                                      {77, 161, 196},
                                                      {135, 206, 235},
                                                      15.f);
    preset.hasLeaves = true;
    preset.leavesSpore = true;
    preset.trunkRadius = 0.04f;

    std::string error;
    if (!preset.isValid(error)) std::cerr << "Invalid L-system preset: " << error << std::endl;
    return preset;
}

/**
 * @brief LSystems::buildTree
 * @return
 */
LSystemPreset LSystems::buildBush() {
    LSystemPreset preset;
    preset.name = "Bush";

    preset.initiator = LSystemPreset::toSymbols("FX");
    preset.rules["F"] = LSystemPreset::toSymbols("F/F-[-F+F]+[\+F-F]");
    preset.rules["X"] = LSystemPreset::toSymbols("+F[/+F]+[-F]");

    preset.angleDegrees = 25.f;
    preset.iterations = 4;
    preset.maxIterations = 4;
    preset.angleJitter = 10.f;
    preset.lengthJitter = 1.f;

    preset.branchMaterial = LSystemPreset::makeMaterial({121, 191, 65},
                                                        {56, 150, 37},
                                                        {121, 191, 65}, 5.f);

    preset.hasLeaves = false;
    preset.trunkRadius = 0.01f;

    std::string error;
    if (!preset.isValid(error)) std::cerr << "Invalid L-system preset: " << error << std::endl;
    return preset;
}

/**
 * @brief LSystems::buildTree
 * @return
 */
LSystemPreset LSystems::buildFrond() {
    LSystemPreset preset;
    preset.name = "Frond";

    preset.initiator = LSystemPreset::toSymbols("X");
    preset.rules["X"] = LSystemPreset::toSymbols("F-[[X]+X]/+F[+FX]/-X");
    preset.rules["F"] = LSystemPreset::toSymbols("FF");

    preset.angleDegrees = 25.f;
    preset.iterations = 6;
    preset.maxIterations = 4;
    preset.angleJitter = 5.f;
    preset.lengthJitter = .2f;

    preset.branchMaterial = LSystemPreset::makeMaterial({107, 153, 44},
                                                        {107, 153, 44},
                                                        {65, 173, 10}, 5.f);

    preset.hasLeaves = false;
    preset.trunkRadius = 0.01f;

    std::string error;
    if (!preset.isValid(error)) std::cerr << "Invalid L-system preset: " << error << std::endl;
    return preset;
}

// generated with Claude (start)
bool LSystems::fromName(const std::string &name, LSystemType &out) {
    if (name == "fanCoral"){
        out = LSystemType::FanCoral;
        return true;
    }
    if (name == "tree") {
        out = LSystemType::Tree;
        return true;
    }
    if (name == "treeSpore") {
        out = LSystemType::TreeSpore;
        return true;
    }
    if (name == "bush") {
        out = LSystemType::Bush;
        return true;
    }
    if (name == "frond") {
        out = LSystemType::Frond;
        return true;
    }
    return false;
}
// generated with Claude (end)