#pragma once
#include <stdint.h>

bool adcBegin();
bool adcRead(uint8_t channel, uint16_t &value);
