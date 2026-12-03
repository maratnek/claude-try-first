#pragma once
#include "raylib.h"
#include "settings.h"

struct PlaneLook {
    Shader shader{};
    int lightLoc = -1;
    bool loaded = false;
    Shader outline{};
    int outlineWidthLoc = -1;
    bool outlineLoaded = false;
};

void LoadPlaneLook(PlaneLook &look);
// Call before UnloadModel: the model would otherwise free the shared shader once per material.
void UnloadPlaneLook(PlaneLook &look, Model &model);

// Cheap enough to call each frame.
void ApplyPlaneLook(PlaneLook &look, Model &model, const GraphicsSettings &gfx);

void UpdatePlaneLight(PlaneLook &look, float yawDeg, float pitchDeg, float rollDeg);

// Inverted hull: draw the plane once more with front faces culled, pushed outward in screen space, in one dark colour.
// Between BeginPlaneOutline and EndPlaneOutline draw the plane with outlinePass = true, then draw it normally.
bool PlaneOutlineActive(const PlaneLook &look, const GraphicsSettings &gfx);
void BeginPlaneOutline(PlaneLook &look, Model &model);
void EndPlaneOutline();
