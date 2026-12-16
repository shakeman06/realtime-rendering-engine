#include "plants/lsystempreset.h"

/**
 * @brief convert letters into symbols when reading l system
 * @param text
 * @return
 */
std::vector<std::string> LSystemPreset::toSymbols(const std::string &text) {
    std::vector<std::string> symbols;
    for (char c : text) {
        symbols.push_back(std::string(1, c));
    }
    return symbols;
}

SceneMaterial LSystemPreset::makeMaterial(glm::vec3 ambient, glm::vec3 diffuse, glm::vec3 specular,
                                          float shininess) {
    SceneMaterial material{};
    material.cAmbient  = glm::vec4(ambient / 255.f, 1.f);
    material.cDiffuse  = glm::vec4(diffuse / 255.f, 1.f);
    material.cSpecular = glm::vec4(specular / 255.f, 1.f);
    material.shininess = shininess;
    return material;
}

/**
 * @brief check if l system is valid type
 * @param error
 * @return
 */
// generated with Claude (start)
bool LSystemPreset::isValid(std::string &error) const {
    if (initiator.empty()) {
        error = name + ": initiator is empty";
        return false;
    }
    if (iterations < 0) {
        error = name + ": iterations must not be negative";
        return false;
    }

    auto known = [&](const std::string &symbol) { return alphabet.count(symbol) > 0; };

    for (const std::string &symbol : initiator) {
        if (!known(symbol)) {
            error = name + ": initiator uses undefined symbol \"" + symbol + "\"";
            return false;
        }
    }
    for (const auto &[symbol, replacement] : rules) {
        if (!known(symbol)) {
            error = name + ": rule for undefined symbol \"" + symbol + "\"";
            return false;
        }
        for (const std::string &s : replacement) {
            if (!known(s)) {
                error = name + ": rule for \"" + symbol + "\" uses undefined symbol \"" + s + "\"";
                return false;
            }
        }
    }
    return true;
}
// generated with Claude (end)