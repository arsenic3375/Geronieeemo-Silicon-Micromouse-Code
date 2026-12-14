#include "hardware/max11615.h"

#include "config.h"
#include "hardware/bus.h"

namespace {

// Setup byte: bit 7 = 1, reference VDD (SEL = 000, so AIN3 stays an input),
// internal clock, unipolar, bit 1 = 1 (do not reset the config register).
constexpr uint8_t SETUP = 0x82;

// Config byte: bit 7 = 0, SCAN = 11 (convert only the selected channel),
// channel in bits 4..1, bit 0 = 1 (single-ended).
uint8_t configFor(uint8_t channel) { return 0x60 | (channel << 1) | 0x01; }

}  // namespace

bool adcBegin() {
  if (!busBegin()) return false;
  return busWrite(cfg::MAX11615_ADDR, &SETUP, 1);
}

bool adcRead(uint8_t channel, uint16_t &value) {
  if (channel > 7) return false;
  uint8_t config = configFor(channel);
  if (!busWrite(cfg::MAX11615_ADDR, &config, 1)) return false;
  uint8_t b[2];
  if (!busRead(cfg::MAX11615_ADDR, b, 2)) return false;  // converts on read
  value = ((b[0] & 0x0F) << 8) | b[1];  // top 4 bits of b[0] read as 1
  return true;
}
