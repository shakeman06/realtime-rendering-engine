#ifndef LSYSTEMOPERATION_H
#define LSYSTEMOPERATION_H

#include "utils/sceneparser.h"
#include <glm/glm.hpp>
#include <vector>

// What the turtle does when it reads a symbol.
// Presets map their own symbols to one of these, so the turtle never hard-codes characters.
enum class LSystemOperation {
    ForwardDraw, // Move forward and draw a line.
    ForwardNoDraw, // Move forward without drawing a line.
    Push, // Start a branch, i.e. push turtle position onto a stack
    Pop, // Complete a branch, i.e. pop turtle position from a stack
    TurnLeft, // Turn left in 3D space (yaw)
    TurnRight, // Turn right in 3D space (yaw)
    PitchUp, // Pitch up in 3D space
    PitchDown, // Pitch down in 3D space
    RollLeft, // Roll left in 3D space
    RollRight, // Roll right in 3D space
    TurnAround, // Turn around in 3D space
    None
};

struct LSystemPreset;   // defined in lsystempreset.h

class LSystemStateManager {
public:
    LSystemStateManager();

    void setPreset(const LSystemPreset &preset);

    void setIterations(int iterations);

    void setPlacement(glm::vec3 basePosition, float height);
    void update();

    const std::vector<RenderShapeData> &getShapes() const;

private:

    const LSystemPreset *m_preset;
    float m_angle;
    int m_iterations;
    float m_stepLength;

    glm::vec3 m_basePosition;
    float m_height;

    std::vector<RenderShapeData> m_shapes;
};

#endif // LSYSTEMOPERATION_H
