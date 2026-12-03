#include "touch_layout.h"
#include <cstdio>

static int failures = 0;

static void Check(bool ok, const char *what) {
    if (!ok) {
        std::printf("FAIL: %s\n", what);
        failures++;
    }
}

static bool Overlaps(const TouchBox &a, const TouchBox &b) {
    return a.x < b.x + b.w && b.x < a.x + a.w && a.y < b.y + b.h && b.y < a.y + a.h;
}

int main() {
    const float screens[] = {1280.0f, 844.0f, 568.0f};
    for (float w : screens) {
        SettingsButtons b = LayoutSettingsButtons(w, 47.0f, 0.0f);
        Check(!Overlaps(b.gfx, b.volDown) && !Overlaps(b.volDown, b.volUp) && !Overlaps(b.gfx, b.volUp), "buttons do not overlap");
        Check(b.volUp.x + b.volUp.w <= w - 47.0f, "inside right safe area");
        Check(b.gfx.y >= 8.0f + 36.0f, "below web fullscreen button");
        Check(b.gfx.y + b.gfx.h <= 85.0f, "above volume readout");
        Check(TouchBoxContains(b.volUp, b.volUp.x + 1.0f, b.volUp.y + 1.0f), "contains inside point");
        Check(!TouchBoxContains(b.volUp, b.volUp.x + b.volUp.w, b.volUp.y), "excludes far edge");
        Check(!TouchBoxContains(b.gfx, b.volDown.x + 1.0f, b.volDown.y + 1.0f), "gfx does not claim volDown");
    }
    const float sizes[][2] = {{1280.0f, 720.0f}, {844.0f, 390.0f}, {667.0f, 375.0f}};
    for (const auto &sz : sizes) {
        const float w = sz[0], h = sz[1];
        DriveButtons d = LayoutDriveButtons(w, h, 47.0f, 21.0f);
        SettingsButtons s = LayoutSettingsButtons(w, 47.0f, 0.0f);
        Check(d.brake.x >= 47.0f && d.brake.y >= 0.0f, "brake inside left/top of screen");
        Check(d.brake.x + d.brake.w <= w - 47.0f && d.brake.y + d.brake.h <= h - 21.0f, "brake inside safe area");
        Check(!Overlaps(d.brake, d.throttleUp) && !Overlaps(d.brake, d.throttleDown), "brake clear of throttle");
        Check(!Overlaps(d.throttleUp, d.throttleDown), "throttle buttons do not overlap");
        Check(!Overlaps(d.brake, s.gfx) && !Overlaps(d.brake, s.volDown) && !Overlaps(d.brake, s.volUp), "brake clear of settings");
        Check(!Overlaps(d.throttleUp, s.volUp) && !Overlaps(d.throttleUp, s.gfx), "throttle clear of settings");
        Check(d.brake.y >= 8.0f + 36.0f, "brake below web fullscreen button");
        Check(TouchBoxContains(d.brake, d.brake.x + 1.0f, d.brake.y + 1.0f), "brake contains inside point");
    }
    Check(BrakeButtonActive(true, false), "brake active after touch in flight");
    Check(!BrakeButtonActive(false, false), "brake inactive before first touch");
    Check(!BrakeButtonActive(true, true), "brake inactive on end screen");
    Check(!BrakeButtonActive(false, true), "brake inactive on end screen without touch");
    return failures == 0 ? 0 : 1;
}
