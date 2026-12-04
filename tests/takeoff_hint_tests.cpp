#include "takeoff_hint.h"
#include <cstdio>
#include <cstring>

static int failures = 0;

static void Check(bool ok, const char *what) {
    if (!ok) {
        std::printf("FAIL: %s\n", what);
        failures++;
    }
}

int main() {
    const PlaneParams p = BiplaneParams();
    const float fast = p.liftoffSpeed + 1.0f;
    const float slow = p.liftoffSpeed * 0.5f;

    Check(GetTakeoffHint(true, false, false, false, 0.0f, 0.0f, p) == TakeoffHint::RaisePower, "idle on the ground asks for power");
    Check(GetTakeoffHint(true, false, false, false, 0.49f, slow, p) == TakeoffHint::RaisePower, "under half power asks for power");
    Check(GetTakeoffHint(true, false, false, false, 0.5f, 0.0f, p) == TakeoffHint::BuildSpeed, "power up, still slow, builds speed");
    Check(GetTakeoffHint(true, false, false, false, 1.0f, p.liftoffSpeed - 0.1f, p) == TakeoffHint::BuildSpeed, "just under rotate speed builds speed");
    Check(GetTakeoffHint(true, false, false, false, 1.0f, p.liftoffSpeed, p) == TakeoffHint::PullUp, "rotate speed asks to pull up");
    Check(GetTakeoffHint(true, false, false, false, 0.0f, fast, p) == TakeoffHint::PullUp, "fast rolling asks to pull up even at zero power");

    Check(GetTakeoffHint(false, false, false, false, 0.0f, 0.0f, p) == TakeoffHint::None, "none outside playing");
    Check(GetTakeoffHint(true, true, false, false, 0.0f, 0.0f, p) == TakeoffHint::None, "none when crashed");
    Check(GetTakeoffHint(true, false, true, false, 0.0f, 0.0f, p) == TakeoffHint::None, "none once the run has flown");
    Check(GetTakeoffHint(true, false, false, true, 1.0f, fast, p) == TakeoffHint::None, "none while airborne");

    Check(std::strcmp(TakeoffHintText(TakeoffHint::RaisePower, false), "Hold W for engine power") == 0, "keyboard power text");
    Check(std::strcmp(TakeoffHintText(TakeoffHint::RaisePower, true), "Tap + for engine power") == 0, "touch power text");
    Check(std::strcmp(TakeoffHintText(TakeoffHint::PullUp, true), "Drag the stick down to take off") == 0, "touch pull text");
    Check(std::strlen(TakeoffHintText(TakeoffHint::None, false)) == 0, "no text for None");
    const float sinkMax = p.landingMaxSinkRate;
    auto L = [&](bool gate, bool airborne, float power, float speed, float agl, float sink) {
        return GetLandingHint(true, false, gate, true, airborne, power, speed, agl, sink, p);
    };
    Check(L(true, true, 0.8f, 30.0f, 60.0f, 0.0f) == LandingHint::CutPower, "high power high up after the gate: cut power");
    Check(L(true, true, 0.3f, 30.0f, 60.0f, 0.0f) == LandingHint::None, "low power: no cut-power hint");
    Check(L(true, true, 0.8f, 30.0f, 10.0f, 0.0f) == LandingHint::None, "no cut-power hint close to the ground");
    Check(L(true, true, 0.0f, 25.0f, 10.0f, sinkMax) == LandingHint::Flare, "sinking fast near the ground: flare");
    Check(L(true, true, 0.0f, 25.0f, 10.0f, sinkMax * 0.5f) == LandingHint::None, "gentle sink near the ground: no flare");
    Check(L(true, true, 0.0f, 25.0f, 40.0f, sinkMax) == LandingHint::None, "fast sink but high: no flare yet");
    Check(L(true, false, 0.0f, 20.0f, 0.0f, 0.0f) == LandingHint::RollOut, "rolling fast after landing: roll out");
    Check(L(true, false, 0.0f, 8.0f, 0.0f, 0.0f) == LandingHint::None, "slow roll: no hint");
    Check(L(false, true, 1.0f, 30.0f, 60.0f, 0.0f) == LandingHint::None, "none before the gate");
    Check(GetLandingHint(true, true, true, true, true, 1.0f, 30.0f, 60.0f, 0.0f, p) == LandingHint::None, "none when crashed");
    Check(GetLandingHint(false, false, true, true, true, 1.0f, 30.0f, 60.0f, 0.0f, p) == LandingHint::None, "none outside playing");
    Check(GetLandingHint(true, false, true, false, false, 0.0f, 20.0f, 0.0f, 0.0f, p) == LandingHint::None, "none before the first flight");
    Check(std::strcmp(LandingHintText(LandingHint::Flare, false), "Flare: ease the DOWN arrow") == 0, "flare text");
    Check(std::strlen(LandingHintText(LandingHint::None, true)) == 0, "no landing text for None");
    return failures == 0 ? 0 : 1;
}
