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
    return failures == 0 ? 0 : 1;
}
