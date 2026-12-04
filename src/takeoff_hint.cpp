#include "takeoff_hint.h"

namespace {
constexpr float kRaisePowerBelow = 0.5f;
constexpr float kCutPowerAbove = 0.3f;
constexpr float kCutPowerMinAgl = 20.0f;
constexpr float kFlareBelowAgl = 12.0f;
constexpr float kFlareSinkFraction = 0.6f;
constexpr float kRollOutSpeed = 8.0f;
}

TakeoffHint GetTakeoffHint(bool playing, bool crashed, bool hasFlown, bool airborne, float enginePower, float speed, const PlaneParams &params) {
    if (!playing || crashed || hasFlown || airborne) return TakeoffHint::None;
    if (speed >= params.liftoffSpeed) return TakeoffHint::PullUp;
    if (enginePower < kRaisePowerBelow) return TakeoffHint::RaisePower;
    return TakeoffHint::BuildSpeed;
}

// Down arrow and a downward stick drag both give positive pitch (nose up), see input.cpp.
const char *TakeoffHintText(TakeoffHint hint, bool touch) {
    switch (hint) {
        case TakeoffHint::RaisePower: return touch ? "Tap + for engine power" : "Hold W for engine power";
        case TakeoffHint::BuildSpeed: return "Gaining speed...";
        case TakeoffHint::PullUp: return touch ? "Drag the stick down to take off" : "Press the DOWN arrow to take off";
        case TakeoffHint::None: break;
    }
    return "";
}

LandingHint GetLandingHint(bool playing, bool crashed, bool gateCrossed, bool hasFlown, bool airborne, float enginePower,
                           float speed, float agl, float sink, const PlaneParams &params) {
    if (!playing || crashed || !gateCrossed || !hasFlown) return LandingHint::None;
    if (!airborne) return speed > kRollOutSpeed ? LandingHint::RollOut : LandingHint::None;
    if (agl <= kFlareBelowAgl && sink >= params.landingMaxSinkRate * kFlareSinkFraction) return LandingHint::Flare;
    if (agl > kCutPowerMinAgl && enginePower > kCutPowerAbove) return LandingHint::CutPower;
    return LandingHint::None;
}

const char *LandingHintText(LandingHint hint, bool touch) {
    switch (hint) {
        case LandingHint::CutPower: return touch ? "Tap - to cut power and glide down" : "Press S to cut power and glide down";
        case LandingHint::Flare: return touch ? "Flare: drag the stick down" : "Flare: ease the DOWN arrow";
        case LandingHint::RollOut: return touch ? "Cut power with -, then hold it to brake" : "Power to 0, then hold S to brake";
        case LandingHint::None: break;
    }
    return "";
}
