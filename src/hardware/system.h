#pragma once
#include <stddef.h>
#include <stdint.h>

float batteryVolts();
bool batteryLow();
// Reboots if watchdogFeed() is not called in time. The ESP32 timer counts in
// whole seconds, so ms is rounded up; the motor driver separately stops the
// motors after cfg::WATCHDOG_MS without commands.
void watchdogBegin(uint32_t ms);
void watchdogFeed();
bool mapSave(const uint8_t *data, size_t n);  // version + checksum
bool mapLoad(uint8_t *data, size_t n);  // false if missing, old or corrupt
void mapErase();
