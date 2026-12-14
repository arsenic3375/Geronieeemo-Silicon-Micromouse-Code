#pragma once
#include <stdint.h>

// Three LEDs (green, yellow, red) and the XIAO's BOOT button.
void uiBegin();
void uiShowMode(uint8_t mode);   // mode 0..7 as binary on green/yellow/red
void uiShowError(uint8_t code);  // red on, code 0..3 on green/yellow
bool uiButtonPressed();  // debounced; true once per press
bool uiButtonHeld(uint32_t ms);  // true while held for at least ms
