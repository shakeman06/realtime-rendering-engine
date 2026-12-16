#ifndef LSYSTEMS_H
#define LSYSTEMS_H

#include "plants/lsystempreset.h"

// The L-systems available to the scene. Code picks one of these for each object.
enum class LSystemType {
    FanCoral,
    Tree,
    TreeSpore,
    Bush,
    Frond
};

/**
 * @brief handles building l systems in 3D
 */
class LSystems {
public:
    // get which preset plant in scene is
    static const LSystemPreset &get(LSystemType type);
    static bool fromName(const std::string &name, LSystemType &out);

private:
    static LSystemPreset buildFanCoral();
    static LSystemPreset buildTree();
    static LSystemPreset buildSporeTree();
    static LSystemPreset buildBush();
    static LSystemPreset buildFrond();

};

#endif // LSYSTEMS_H
