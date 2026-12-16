#ifndef TURTLE_H
#define TURTLE_H

#include "plants/lsystempreset.h"
#include <glm/glm.hpp>
#include <string>
#include <vector>

struct Segment {
    glm::vec3 start;
    glm::vec3 end;
    float radius;
    int depth;
    bool isTip = false;
};

struct TurtleState {
    glm::vec3 pos{0.f};
    glm::vec3 H{0.f, 1.f, 0.f};
    glm::vec3 L{-1.f, 0.f, 0.f};
    glm::vec3 U{0.f, 0.f, 1.f};
    float length = 1.f;
    float radius = 1.f;
    int depth = 0;
    int lastSegment = -1;
};

struct TurtleSettings {
    float angleDegrees = 25.f;
    float stepLength = 1.f;
};

class Turtle {
public:
    static std::vector<Segment> interpret(const std::vector<std::string> &symbols,
                                          const LSystemPreset &preset,
                                          const TurtleSettings &settings);

private:
    static void rotatePair(glm::vec3 &a, glm::vec3 &b, glm::vec3 axis, float angle);
    static void orthonormalize(TurtleState &t);
    static glm::mat3 rotationMatrix(glm::vec3 axis, float angle);
};

#endif // TURTLE_H
