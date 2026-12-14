#pragma once
#include <stdint.h>

// Speeds are -800..800 (full reverse..full forward), positive drives forward.
bool motorsBegin();  // reinit, clear reset flag, set timeout
void motorsSet(int left, int right);
void motorsStop();     // active brake
bool motorsHealthy();  // false after a driver reset, fault, power loss or I2C error
uint16_t motorsStatusFlags();  // raw driver flags, for debugging
