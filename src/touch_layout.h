#pragma once

struct TouchBox {
    float x = 0.0f;
    float y = 0.0f;
    float w = 0.0f;
    float h = 0.0f;
};

struct SettingsButtons {
    TouchBox gfx;
    TouchBox volDown;
    TouchBox volUp;
};

// The web Fullscreen button sits at top 8 / right 8 and is about 35 px tall, so these start 48 px below the safe-area top.
SettingsButtons LayoutSettingsButtons(float screenWidth, float safeRight, float safeTop);

struct DriveButtons {
    TouchBox throttleUp;
    TouchBox throttleDown;
    TouchBox brake;
};

// Throttle column hugs the bottom-right safe corner; BRAKE sits left of the lower throttle button, bottom-aligned.
DriveButtons LayoutDriveButtons(float screenWidth, float screenHeight, float safeRight, float safeBottom);

// BRAKE is drawn only after the first touch and overlaps the end-screen MENU button on phone landscape, so end buttons win.
bool BrakeButtonActive(bool touchUsed, bool endButtonsActive);

bool TouchBoxContains(const TouchBox &box, float px, float py);
