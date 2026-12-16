#ifndef LSYSTEMGENERATOR_H
#define LSYSTEMGENERATOR_H

#include "plants/lsystempreset.h"
#include <string>
#include <vector>

// Stage 1: string rewriting.
class LSystemGenerator {
public:
    static std::vector<std::string> generate(const LSystemPreset &preset, int iterations,
                                             std::size_t maxSymbols = 100000);
};

#endif // LSYSTEMGENERATOR_H
