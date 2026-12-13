#pragma once
#include <stdint.h>

bool expanderBegin();  // write outputs before setting pin directions
bool expanderWrite(uint8_t pin, bool level);
