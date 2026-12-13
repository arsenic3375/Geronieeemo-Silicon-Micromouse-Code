#pragma once
#include <stdint.h>

void encodersBegin();
void encodersReset();
void encodersRead(int32_t &left, int32_t &right);  // atomic copy
