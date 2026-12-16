#include "plants/lsystemgenerator.h"
#include <iostream>

/**
 * @brief generating L-system in symbol format, replacing symbols according to preset rules
 * @param preset
 * @param iterations
 * @param maxSymbols
 * @return
 */
std::vector<std::string> LSystemGenerator::generate(const LSystemPreset &preset, int iterations,
                                                    std::size_t maxSymbols) {
    std::vector<std::string> current = preset.initiator;

    // for each iteration/gen of branches
    for (int i = 0; i < iterations; i++) {
        std::vector<std::string> next;
        next.reserve(current.size() * 2);

        // for each symbol in current queue
        for (const std::string &symbol : current) {
            auto rule = preset.rules.find(symbol);
            if (rule != preset.rules.end()) {
                // replace symbols according to preset rules
                next.insert(next.end(), rule->second.begin(), rule->second.end());
            } else {
                // no replace, just keep existing symbol
                next.push_back(symbol);
            }
        }

        // generated with Claude (start)
        // check that does not exceed symbol max
        if (next.size() > maxSymbols) {
            std::cerr << "L-system \"" << preset.name << "\" stopped at iteration " << i
                      << ": the next iteration would have " << next.size() << " symbols." << std::endl;
            break;
        }
        // generated with Claude (end)
        current = std::move(next);
    }

    return current;
}