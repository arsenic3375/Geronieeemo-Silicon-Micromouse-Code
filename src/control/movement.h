#pragma once
#include <stdint.h>

enum class MoveResult { Ok, Blocked, Stalled, Timeout, Fault };

MoveResult forward(uint8_t cells);
MoveResult turnLeft();
MoveResult turnRight();
MoveResult turnAround();
void alignToFrontWall();
void emergencyStop();
