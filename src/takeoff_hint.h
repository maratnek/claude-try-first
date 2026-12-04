#pragma once
#include "flight.h"

enum class TakeoffHint { None, RaisePower, BuildSpeed, PullUp };

TakeoffHint GetTakeoffHint(bool playing, bool crashed, bool hasFlown, bool airborne, float enginePower, float speed, const PlaneParams &params);

const char *TakeoffHintText(TakeoffHint hint, bool touch);

enum class LandingHint { None, CutPower, Flare, RollOut };

// Only after the gate is crossed and until the run ends. agl is height of the wheels above the ground, sink in m/s (SinkRate).
LandingHint GetLandingHint(bool playing, bool crashed, bool gateCrossed, bool hasFlown, bool airborne, float enginePower,
                           float speed, float agl, float sink, const PlaneParams &params);

const char *LandingHintText(LandingHint hint, bool touch);
