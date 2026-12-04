#include "pause.h"

float ClampFrameDt(float dt) {
    return dt > kMaxFrameDt ? kMaxFrameDt : dt;
}

bool ShouldAutoPause(bool wasFocused, bool focused, bool playing, bool suppressed) {
    return wasFocused && !focused && playing && !suppressed;
}
