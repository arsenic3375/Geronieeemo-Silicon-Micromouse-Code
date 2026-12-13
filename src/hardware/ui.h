#pragma once
#include <stdint.h>

void uiBegin();
void uiShowMode(uint8_t mode);
void uiShowError(uint8_t code);
bool uiButtonPressed();  // debounced
bool uiButtonHeld(uint32_t ms);
