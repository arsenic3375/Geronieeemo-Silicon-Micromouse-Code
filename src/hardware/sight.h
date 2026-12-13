#pragma once

struct IrReadings { float left, frontLeft, frontRight, right; };  // mm
struct WallView   { bool left, front, right; };

bool sightBegin();  // all emitters off
bool sightRead(IrReadings &out);
WallView sightWalls(const IrReadings &r);
