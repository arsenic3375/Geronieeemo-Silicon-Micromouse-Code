#pragma once
#include <stddef.h>
#include <stdint.h>

float batteryVolts();
bool batteryLow();
void watchdogBegin(uint32_t ms);
void watchdogFeed();
bool mapSave(const uint8_t *data, size_t n);  // version + checksum
bool mapLoad(uint8_t *data, size_t n);
void mapErase();
