#pragma once
#include <stdint.h>

// Quadrature counts, positive when the wheel drives the robot forward.
void encodersBegin();
void encodersReset();
void encodersRead(int32_t &left, int32_t &right);  // atomic copy, raw counts
void encodersReadMm(float &left, float &right);    // mm since reset
