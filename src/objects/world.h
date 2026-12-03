#pragma once
#include "raylib.h"
#include "settings.h"
#include "scatter.h"
#include "clouds.h"
#include "rain.h"
#include "snow.h"
#include <vector>

struct Obstacle {
    Vector3 position;
    float radius;
    bool soft = false;
};

enum class ObstacleHit { None, Soft, Hard };

struct WorldState {
    int gridSize = 0;
    float worldSize = 0.0f;
    float maxHeight = 0.0f;
    float flatHalfWidth = 0.0f;  // flight corridor kept flat around x=0
    float edgeFade = 0.0f;
    std::vector<float> heights;   // gridSize * gridSize, row-major
    Model terrainModel{};
    std::vector<unsigned char> terrainShadedColors;  // RGBA per vertex
    std::vector<unsigned char> terrainReliefColors;  // shaded + valley/ridge tint
    std::vector<unsigned char> terrainFlatColors;
    std::vector<unsigned char> terrainCelColors;        // sun-lit bands instead of smooth shading
    std::vector<unsigned char> terrainCelReliefColors;  // sun-lit bands + valley/ridge tint
    int terrainColorMode = -1;  // 0 flat, 1 shaded, 2 relief, 3 sun bands, 4 sun bands + relief
    Texture2D groundDetail{};
    bool groundDetailOn = false;
    std::vector<Obstacle> obstacles;
    ScatterState scatter;
    CloudsState clouds;
    RainState rain;
    SnowState snow;
    bool snowRun = false;
};

// Builds the terrain heightmap (shape from the level definition) and obstacle layout. Call once at startup.
void GenerateWorld(WorldState &world, const GraphicsSettings &gfx);

// Ground height (meters) at the given world X/Z, bilinear-free nearest sample.
float GetGroundHeight(const WorldState &world, float worldX, float worldZ);

// Adds a hard obstacle (crashes the plane) centered height meters above the ground.
void AddHardObstacle(WorldState &world, float x, float z, float height, float radius);

// Adds a soft obstacle (bush/treetop canopy; damages the plane) centered height meters above the ground.
void AddSoftObstacle(WorldState &world, float x, float z, float height, float radius);

// Hard wins over soft when the plane overlaps both.
ObstacleHit CheckObstacleHit(const WorldState &world, Vector3 planePosition, float planeRadius);

// Rain and snow are mutually exclusive: when both counts are > 0 the run's weather alternates (see AdvanceWeather); a count of 0 disables that kind.
void AdvanceWeather(WorldState &world);
int ActiveRainDrops(const WorldState &world, const GraphicsSettings &gfx);
int ActiveSnowFlakes(const WorldState &world, const GraphicsSettings &gfx);

void UnloadWorld(WorldState &world);
