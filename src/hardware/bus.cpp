#include "hardware/bus.h"

#include <Arduino.h>
#include <Wire.h>

#include "config.h"

namespace {
bool started = false;
}

bool busBegin() {
  if (started) return true;
  started = Wire.begin(cfg::PIN_I2C_SDA, cfg::PIN_I2C_SCL, cfg::I2C_HZ);
  Wire.setTimeOut(10);  // ms; a stuck device must not stall the control loop
  return started;
}

bool busWrite(uint8_t addr, const uint8_t *data, size_t n) {
  Wire.beginTransmission(addr);
  Wire.write(data, n);
  return Wire.endTransmission() == 0;
}

bool busWriteReg(uint8_t addr, uint8_t reg, uint8_t value) {
  const uint8_t buf[2] = {reg, value};
  return busWrite(addr, buf, 2);
}

bool busRead(uint8_t addr, uint8_t *data, size_t n) {
  if (Wire.requestFrom(addr, (uint8_t)n) != n) return false;
  for (size_t i = 0; i < n; i++) data[i] = Wire.read();
  return true;
}

bool busReadRegs(uint8_t addr, uint8_t reg, uint8_t *data, size_t n) {
  Wire.beginTransmission(addr);
  Wire.write(reg);
  if (Wire.endTransmission(false) != 0) return false;  // repeated start
  return busRead(addr, data, n);
}
