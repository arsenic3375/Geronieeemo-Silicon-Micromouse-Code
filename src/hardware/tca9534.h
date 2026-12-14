#pragma once
#include <stdint.h>

// Bit n of a mask is pin Pn. Pins not in outputMask stay inputs.
bool expanderBegin(uint8_t outputMask, uint8_t levels);  // writes levels first
bool expanderWrite(uint8_t pin, bool level);
bool expanderWriteAll(uint8_t levels);
