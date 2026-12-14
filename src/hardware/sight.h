#pragma once
#include <stdint.h>

#include "config.h"

struct IrReadings {  // mm from each sensor to the nearest reflection
  float left, leftDiag, frontLeft, frontRight, rightDiag, right;
};
struct WallView { bool left, front, right; };

bool sightBegin();  // all emitters off
bool sightRead(IrReadings &out);  // ~3 ms: one emitter at a time
WallView sightWalls(const IrReadings &r);

// For calibration: raw ADC counts, emitter off and on, in IR1..IR6 order.
bool sightReadRaw(uint16_t ambient[cfg::IR_COUNT], uint16_t lit[cfg::IR_COUNT]);
