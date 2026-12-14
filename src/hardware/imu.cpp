#include "hardware/imu.h"

#include <Arduino.h>
#include <math.h>

#include "config.h"
#include "hardware/bus.h"
#include "hardware/system.h"

namespace {

// BMI160 registers
constexpr uint8_t REG_CHIP_ID    = 0x00;
constexpr uint8_t REG_PMU_STATUS = 0x03;
constexpr uint8_t REG_GYR_Z_L    = 0x10;  // Z low byte, high byte follows
constexpr uint8_t REG_GYR_CONF   = 0x42;
constexpr uint8_t REG_GYR_RANGE  = 0x43;
constexpr uint8_t REG_CMD        = 0x7E;

constexpr uint8_t CHIP_ID          = 0xD1;
constexpr uint8_t CMD_SOFT_RESET   = 0xB6;
constexpr uint8_t CMD_GYR_NORMAL   = 0x15;
constexpr uint8_t GYR_CONF_400HZ   = 0x2A;  // normal filter, 400 Hz output
constexpr uint8_t GYR_RANGE_1000   = 0x01;  // ±1000 °/s
constexpr float   LSB_PER_DPS      = 32.8f;

// Z points up out of the chip, so a counter-clockwise turn reads positive.
// TODO: set to +1 if the board is mounted upside down (test/test_imu).
constexpr float DIRECTION = -1.0f;

constexpr int   CAL_SAMPLES    = 400;
constexpr float CAL_MAX_STDDEV = 0.5f;  // °/s; more means the robot moved

float bias = 0.0f;     // raw °/s at rest
float heading = 0.0f;
float rate = 0.0f;     // clockwise °/s, bias removed

bool readRawDps(float &dps) {
  uint8_t b[2];
  if (!busReadRegs(cfg::BMI160_ADDR, REG_GYR_Z_L, b, 2)) return false;
  dps = (int16_t)(b[0] | (b[1] << 8)) / LSB_PER_DPS;
  return true;
}

}  // namespace

bool imuBegin() {
  if (!busBegin()) return false;
  uint8_t id = 0;
  if (!busReadRegs(cfg::BMI160_ADDR, REG_CHIP_ID, &id, 1) || id != CHIP_ID)
    return false;

  busWriteReg(cfg::BMI160_ADDR, REG_CMD, CMD_SOFT_RESET);
  delay(15);
  busWriteReg(cfg::BMI160_ADDR, REG_CMD, CMD_GYR_NORMAL);
  delay(80);  // gyro start-up time
  busWriteReg(cfg::BMI160_ADDR, REG_GYR_CONF, GYR_CONF_400HZ);
  busWriteReg(cfg::BMI160_ADDR, REG_GYR_RANGE, GYR_RANGE_1000);

  uint8_t pmu = 0;
  if (!busReadRegs(cfg::BMI160_ADDR, REG_PMU_STATUS, &pmu, 1)) return false;
  heading = rate = 0.0f;
  return ((pmu >> 2) & 0x3) == 0x1;  // gyro in normal mode
}

bool imuCalibrate() {
  float sum = 0.0f, sumSq = 0.0f;
  int n = 0;
  for (int i = 0; i < CAL_SAMPLES; i++) {
    float dps;
    if (readRawDps(dps)) {
      sum += dps;
      sumSq += dps * dps;
      n++;
    }
    watchdogFeed();
    delayMicroseconds(2500);  // one new sample at 400 Hz
  }
  if (n < CAL_SAMPLES / 2) return false;
  float mean = sum / n;
  float stddev = sqrtf(fmaxf(sumSq / n - mean * mean, 0.0f));
  if (stddev > CAL_MAX_STDDEV) return false;
  bias = mean;
  return true;
}

void imuUpdate(float dt) {
  float dps;
  if (readRawDps(dps)) rate = DIRECTION * (dps - bias);
  // On a failed read, keep integrating the last good rate.
  heading += rate * dt;
}

float imuHeadingDeg() { return heading; }
float imuRateDps() { return rate; }
void imuSetHeading(float deg) { heading = deg; }
