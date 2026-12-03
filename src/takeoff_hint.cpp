#include "takeoff_hint.h"

namespace {
constexpr float kRaisePowerBelow = 0.5f;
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
