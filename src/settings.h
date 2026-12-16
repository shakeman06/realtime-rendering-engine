#ifndef SETTINGS_H
#define SETTINGS_H

#include <string>

struct Settings {
    std::string sceneFilePath;
    int shapeParameter1 = 25;
    int shapeParameter2 = 25;

    float nearPlane = 0.01;
    float farPlane = 100;

    int density = 10;
    float life = 1.f;

    int iterations = 6;

    bool bloomEnabled = false;
    bool toneMappingEnabled = false;
    bool asciiEnabled = false;
    bool asciiColor = true;
    float exposure = 1.0f;
    float bloomThreshold = 1.0f;
    float bloomIntensity = 0.6f;
    int asciiCellSize = 8;
    float asciiContrast = 0.6f;
    int asciiMaxGlyph = 8;

    float depthNear = 3.8f;
    float depthFar = 6.0f;
    float depthDim = 0.0f;
};

extern Settings settings;

#endif // SETTINGS_H
