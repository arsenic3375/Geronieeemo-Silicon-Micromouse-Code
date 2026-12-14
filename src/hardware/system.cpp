#include "hardware/system.h"

#include <Arduino.h>
#include <Preferences.h>
#include <esp_task_wdt.h>

#include "config.h"

namespace {

constexpr uint8_t MAP_VERSION = 1;  // bump when the map format changes
constexpr char NAMESPACE[] = "mouse";
bool watchdogOn = false;

uint16_t checksum(const uint8_t *data, size_t n) {  // Fletcher-16
  uint16_t a = 0, b = 0;
  for (size_t i = 0; i < n; i++) {
    a = (a + data[i]) % 255;
    b = (b + a) % 255;
  }
  return (b << 8) | a;
}

}  // namespace

float batteryVolts() {
  uint32_t mv = 0;
  for (int i = 0; i < 8; i++) mv += analogReadMilliVolts(cfg::PIN_BATTERY);
  return mv / 8 / 1000.0f * cfg::BATTERY_DIVIDER;
}

bool batteryLow() { return batteryVolts() < cfg::BATTERY_MIN_VOLTS; }

void watchdogBegin(uint32_t ms) {
  uint32_t seconds = (ms + 999) / 1000;
  esp_task_wdt_init(seconds, true);  // reconfigures it if already running
  if (esp_task_wdt_add(nullptr) == ESP_OK) watchdogOn = true;
}

void watchdogFeed() {
  if (watchdogOn) esp_task_wdt_reset();
}

// Saved as three keys. If power fails between writes, the checksum no
// longer matches and mapLoad() refuses the map.
bool mapSave(const uint8_t *data, size_t n) {
  Preferences p;
  if (!p.begin(NAMESPACE, false)) return false;
  bool ok = p.putBytes("map", data, n) == n &&
            p.putUShort("sum", checksum(data, n)) &&
            p.putUChar("ver", MAP_VERSION);
  p.end();
  return ok;
}

bool mapLoad(uint8_t *data, size_t n) {
  Preferences p;
  if (!p.begin(NAMESPACE, true)) return false;
  bool ok = p.getUChar("ver", 0) == MAP_VERSION &&
            p.getBytesLength("map") == n &&
            p.getBytes("map", data, n) == n &&
            p.getUShort("sum", 0) == checksum(data, n);
  p.end();
  return ok;
}

void mapErase() {
  Preferences p;
  if (!p.begin(NAMESPACE, false)) return;
  p.clear();
  p.end();
}
