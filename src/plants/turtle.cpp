#include "plants/turtle.h"

#include <cmath>
#include <stack>
#include <glm/gtc/constants.hpp>
#include <random>

/**
 * Reads each symbol, looks up its operation in the preset's alphabet, and moves or turns the turtle.
 */
std::vector<Segment> Turtle::interpret(const std::vector<std::string> &symbols,
                                       const LSystemPreset &preset,
                                       const TurtleSettings &settings) {
    std::vector<Segment> segments;
    std::stack<TurtleState> stack;

    TurtleState t;
    t.length = settings.stepLength;

    // factor in jitter:
    // generated with Claude (start)
    std::mt19937 rng(38292);
    std::uniform_real_distribution<float> dist(-1.f, 1.f);
    auto angle = [&]() {
        return glm::radians(preset.angleDegrees + preset.angleJitter * dist(rng));
    };
    // generated with Claude (end)

    for (const std::string &symbol : symbols) {
        auto entry = preset.alphabet.find(symbol);
        if (entry == preset.alphabet.end()) continue;    // unknown symbol: ignore
        LSystemOperation op = entry->second;
        float len = t.length * (1.f + preset.lengthJitter * dist(rng));

        switch (op) {
        case LSystemOperation::ForwardDraw: {
            Segment s;
            s.start = t.pos;
            s.end = t.pos + t.H * len;
            s.radius = t.radius;
            s.depth = t.depth;
            segments.push_back(s);
            t.lastSegment = int(segments.size()) - 1;
            t.pos = s.end;
            break;
        }
        case LSystemOperation::ForwardNoDraw:
            t.pos += t.H * len;
            break;

        case LSystemOperation::TurnLeft:   rotatePair(t.H, t.L, t.U,  angle()); break;
        case LSystemOperation::TurnRight:  rotatePair(t.H, t.L, t.U, -angle()); break;
        case LSystemOperation::PitchDown:  rotatePair(t.H, t.U, t.L,  angle()); break;
        case LSystemOperation::PitchUp:    rotatePair(t.H, t.U, t.L, -angle()); break;
        case LSystemOperation::RollLeft:   rotatePair(t.L, t.U, t.H,  angle()); break;
        case LSystemOperation::RollRight:  rotatePair(t.L, t.U, t.H, -angle()); break;
        case LSystemOperation::TurnAround: rotatePair(t.H, t.L, t.U, glm::pi<float>()); break;

        case LSystemOperation::Push:
            stack.push(t);
            t.depth += 1;
            t.radius *= preset.branchShrink;
            t.lastSegment = -1;                      // new branch: nothing drawn yet
            break;

        case LSystemOperation::Pop:
            if (stack.empty()) break;                // unmatched ']': ignore
            if (t.lastSegment >= 0) segments[t.lastSegment].isTip = true;
            t = stack.top();
            stack.pop();
            break;

        case LSystemOperation::None:
            break;
        }
        orthonormalize(t);
    }

    // the last branch that was still open also ends in a tip
    if (t.lastSegment >= 0) segments[t.lastSegment].isTip = true;

    return segments;
}

// generated with Claude (start)
void Turtle::rotatePair(glm::vec3 &a, glm::vec3 &b, glm::vec3 axis, float angle) {
    glm::mat3 R = rotationMatrix(axis, angle);
    a = R * a;
    b = R * b;
}

void Turtle::orthonormalize(TurtleState &t) {
    t.H = glm::normalize(t.H);
    t.L = glm::normalize(glm::cross(t.U, t.H));
    t.U = glm::cross(t.H, t.L);
}
// generated with Claude (end)

glm::mat3 Turtle::rotationMatrix(glm::vec3 axis, float angle) {
    glm::vec3 u = glm::normalize(axis);
    float c = std::cos(angle);
    float s = std::sin(angle);

    // cross-product matrix [u]x, written column by column (glm is column-major)
    glm::mat3 crossU(  0.f,  u.z, -u.y,
                     -u.z,  0.f,  u.x,
                     u.y, -u.x,  0.f);

    return c * glm::mat3(1.f) + s * crossU + (1.f - c) * glm::outerProduct(u, u);
}