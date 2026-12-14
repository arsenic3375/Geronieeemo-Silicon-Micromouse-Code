#include "hardware/tca9534.h"

#include "config.h"
#include "hardware/bus.h"

namespace {

constexpr uint8_t REG_OUTPUT = 0x01;
constexpr uint8_t REG_CONFIG = 0x03;  // 1 = input, 0 = output

uint8_t outputs = 0;  // copy of the output register

}  // namespace

bool expanderBegin(uint8_t outputMask, uint8_t levels) {
  if (!busBegin()) return false;
  // Set the levels before making the pins outputs, so no pin glitches on.
  if (!expanderWriteAll(levels)) return false;
  return busWriteReg(cfg::TCA9534_ADDR, REG_CONFIG, (uint8_t)~outputMask);
}

bool expanderWrite(uint8_t pin, bool level) {
  uint8_t next = level ? (outputs | (1 << pin)) : (outputs & ~(1 << pin));
  return expanderWriteAll(next);
}

bool expanderWriteAll(uint8_t levels) {
  if (!busWriteReg(cfg::TCA9534_ADDR, REG_OUTPUT, levels)) return false;
  outputs = levels;
  return true;
}
