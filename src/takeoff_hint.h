#pragma once
#include "flight.h"

enum class TakeoffHint { None, RaisePower, BuildSpeed, PullUp };

TakeoffHint GetTakeoffHint(bool playing, bool crashed, bool hasFlown, bool airborne, float enginePower, float speed, const PlaneParams &params);

const char *TakeoffHintText(TakeoffHint hint, bool touch);
