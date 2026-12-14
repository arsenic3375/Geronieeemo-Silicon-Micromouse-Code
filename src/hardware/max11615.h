#pragma once
#include <stdint.h>

bool adcBegin();
bool adcRead(uint8_t channel, uint16_t &value);  // 0..4095, full scale = 3.3 V
