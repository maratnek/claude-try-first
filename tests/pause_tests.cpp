#include "pause.h"
#include <cstdio>

static int failures = 0;

static void Check(bool ok, const char *what) {
    if (!ok) {
        std::printf("FAIL: %s\n", what);
        failures++;
    }
}

int main() {
    Check(ClampFrameDt(1.0f / 60.0f) == 1.0f / 60.0f, "normal frame untouched");
    Check(ClampFrameDt(0.0f) == 0.0f, "zero untouched");
    Check(ClampFrameDt(kMaxFrameDt) == kMaxFrameDt, "limit untouched");
    Check(ClampFrameDt(30.0f) == kMaxFrameDt, "background-tab stall clamped");

    Check(ShouldAutoPause(true, false, true, false), "focus lost while playing pauses");
    Check(!ShouldAutoPause(false, false, true, false), "already unfocused does not re-pause");
    Check(!ShouldAutoPause(true, true, true, false), "focused does not pause");
    Check(!ShouldAutoPause(true, false, false, false), "not playing does not pause");
    Check(!ShouldAutoPause(true, false, true, true), "suppressed does not pause");
    return failures == 0 ? 0 : 1;
}
