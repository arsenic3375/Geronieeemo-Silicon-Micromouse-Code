#include "hardware/motors.h"

#include <Arduino.h>
#include <Motoron.h>

#include "config.h"
#include "hardware/bus.h"

namespace {

// TODO: set to -1 for a motor that spins backwards on a positive speed.
constexpr int8_t LEFT_SIGN  = 1;
constexpr int8_t RIGHT_SIGN = 1;

constexpr int16_t MAX_SPEED = 800;
constexpr uint32_t STATUS_PERIOD_MS = 20;  // limit status reads on the bus

// Any of these means the motors cannot be trusted until motorsBegin().
constexpr uint16_t BAD_FLAGS =
    (1 << MOTORON_STATUS_FLAG_PROTOCOL_ERROR) |
    (1 << MOTORON_STATUS_FLAG_CRC_ERROR) |
    (1 << MOTORON_STATUS_FLAG_MOTOR_FAULT_LATCHED) |
    (1 << MOTORON_STATUS_FLAG_NO_POWER_LATCHED) |
    (1 << MOTORON_STATUS_FLAG_RESET) |
    (1 << MOTORON_STATUS_FLAG_MOTOR_FAULTING) |
    (1 << MOTORON_STATUS_FLAG_NO_POWER);

MotoronI2C mc(cfg::MOTORON_ADDR);
bool busError = false;
uint16_t flags = 0;
uint32_t lastStatusMs = 0;

int16_t clampSpeed(int v) {
  return v > MAX_SPEED ? MAX_SPEED : (v < -MAX_SPEED ? -MAX_SPEED : v);
}

void checkError() {
  if (mc.getLastError()) busError = true;
}

void readStatus() {
  flags = mc.getStatusFlags();
  checkError();
  lastStatusMs = millis();
}

// Sends one speed per channel in a single command.
void sendSpeeds(int16_t left, int16_t right) {
  int16_t s[2];
  s[cfg::MOTOR_LEFT - 1] = left;
  s[cfg::MOTOR_RIGHT - 1] = right;
  mc.setAllSpeeds(s[0], s[1]);
  checkError();
}

}  // namespace

bool motorsBegin() {
  if (!busBegin()) return false;
  busError = false;
  mc.reinitialize();
  mc.disableCrc();
  mc.clearResetFlag();
  // Configure only after clearing the reset flag: if the driver resets
  // later, it stays stopped until this runs again.
  mc.setErrorResponse(MOTORON_ERROR_RESPONSE_BRAKE);
  mc.setCommandTimeoutMilliseconds(cfg::WATCHDOG_MS);  // stops if loop hangs
  for (uint8_t ch = 1; ch <= 2; ch++) {
    mc.setMaxAcceleration(ch, 0);  // movement code does its own ramps
    mc.setMaxDeceleration(ch, 0);
  }
  mc.clearMotorFaultUnconditional();
  checkError();
  readStatus();
  return motorsHealthy();
}

void motorsSet(int left, int right) {
  sendSpeeds(clampSpeed(LEFT_SIGN * left), clampSpeed(RIGHT_SIGN * right));
}

void motorsStop() {
  mc.setBrakingNow(cfg::MOTOR_LEFT, MAX_SPEED);
  mc.setBrakingNow(cfg::MOTOR_RIGHT, MAX_SPEED);
  checkError();
}

bool motorsHealthy() {
  if (millis() - lastStatusMs >= STATUS_PERIOD_MS) readStatus();
  return !busError && !(flags & BAD_FLAGS);
}

uint16_t motorsStatusFlags() {
  readStatus();
  return flags;
}
