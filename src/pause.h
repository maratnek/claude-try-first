#pragma once

constexpr float kMaxFrameDt = 0.1f;

float ClampFrameDt(float dt);

// Fires once on the focused -> unfocused edge, so a window that never reports focus (e.g. Xvfb without a
// window manager) cannot pause the game. suppressed is for scripted runs that must stay deterministic.
bool ShouldAutoPause(bool wasFocused, bool focused, bool playing, bool suppressed);
