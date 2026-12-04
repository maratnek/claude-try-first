#pragma once
#ifdef __APPLE__
#include <TargetConditionals.h>
#endif

#if defined(__EMSCRIPTEN__) || (defined(__APPLE__) && TARGET_OS_IPHONE)
#define SETTINGS_MOBILE_OR_WEB 1
#endif

enum class GraphicsPreset { Low, Medium, High };

struct GraphicsSettings {
    GraphicsPreset preset = GraphicsPreset::High;
    bool distanceMarkers = true;
    bool obstacleWires = true;
    bool characters = true;
    bool propBlur = true;
    bool pilotHead = true;
    bool damageVisuals = true;
    bool blobShadow = true;
    bool planeShadow = true;
    bool terrainColors = true;
    bool skyGradient = true;
    bool skyBands = true;
    bool sunDisc = true;
    bool horizonHaze = true;
    bool groundDetail = true;
    bool terrainRelief = true;
    bool terrainSunBands = true;
    bool planeShading = true;
    bool planeOutline = true;
    bool treeCards = true;
    float scatterDensity = 1.0f;
    bool cloudCel = true;
    int cloudCount = 30;
    int smokePuffs = 64;
    int debrisPieces = 12;
    bool explosionFire = true;
    int explosionSmoke = 64;
    int speedStreaks = 40;
    int rainDrops = 200;
    int snowFlakes = 200;
};

void ApplyGraphicsPreset(GraphicsSettings &settings, GraphicsPreset preset);
void CycleGraphicsPreset(GraphicsSettings &settings);
const char *GraphicsPresetName(const GraphicsSettings &settings);

// Low on Web/mobile, High on desktop; on desktop a saved choice overrides that.
void InitGraphicsSettings(GraphicsSettings &settings);
void SaveGraphicsSettings(const GraphicsSettings &settings);
