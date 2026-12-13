// Convention: heading in degrees, clockwise (right turn) is positive.
#include "control/movement.h"

#include <Arduino.h>
#include <math.h>

#include "config.h"
#include "control/pid.h"
#include "control/profile.h"
#include "hardware/encoders.h"
#include "hardware/imu.h"
#include "hardware/motors.h"
#include "hardware/sight.h"
#include "hardware/system.h"

namespace {

// All of these need tuning on the robot.
const float SPEED_FF       = 1.5f;    // motor units per mm/s
const float MIN_SPEED      = 40.0f;   // mm/s, overcomes friction
const float SIDE_TARGET_MM = 45.0f;   // side reading when centered
const float FRONT_STOP_MM  = 45.0f;   // front reading at cell center
const float CENTER_GAIN    = 0.2f;    // degrees of steering per mm
const float MAX_STEER_DEG  = 8.0f;
const float TURN_GAIN      = 4.0f;    // mm/s of wheel speed per degree
const float TURN_MAX       = 200.0f;  // mm/s

Pid leftPid(1.0f, 2.0f, 0.0f, 300.0f);
Pid rightPid(1.0f, 2.0f, 0.0f, 300.0f);
Pid headingPid(6.0f, 0.0f, 0.1f, 150.0f);  // degrees -> mm/s

int32_t lastLeft, lastRight;
float travelled;  // mm since startMove()
uint32_t lastUs;

float limit(float v, float m) { return v > m ? m : (v < -m ? -m : v); }

float wrap180(float a) {
  while (a >= 180.0f) a -= 360.0f;
  while (a < -180.0f) a += 360.0f;
  return a;
}

// Nearest multiple of 90 degrees, so drift does not add up between moves.
float gridHeading() { return roundf(imuHeadingDeg() / 90.0f) * 90.0f; }

void startMove() {
  encodersReset();
  lastLeft = lastRight = 0;
  travelled = 0.0f;
  leftPid.reset();
  rightPid.reset();
  headingPid.reset();
  lastUs = micros();
}

// Waits for the next control tick and returns the real time step.
float controlStep() {
  const uint32_t period = (uint32_t)(cfg::CONTROL_DT_S * 1e6f);
  while (micros() - lastUs < period) {}
  uint32_t now = micros();
  float dt = (now - lastUs) * 1e-6f;
  lastUs = now;
  watchdogFeed();
  imuUpdate(dt);
  return dt;
}

void wheelSpeedControl(float leftTarget, float rightTarget, float dt) {
  const float mmPerTick = 3.14159265f * cfg::WHEEL_DIAM_MM / cfg::TICKS_PER_REV;
  int32_t l, r;
  encodersRead(l, r);
  float dl = (l - lastLeft) * mmPerTick;
  float dr = (r - lastRight) * mmPerTick;
  lastLeft = l;
  lastRight = r;
  travelled += (dl + dr) * 0.5f;

  float lc = SPEED_FF * leftTarget + leftPid.update(leftTarget - dl / dt, dt);
  float rc = SPEED_FF * rightTarget + rightPid.update(rightTarget - dr / dt, dt);
  motorsSet((int)limit(lc, 800.0f), (int)limit(rc, 800.0f));
}

// Positive means "steer right". Zero when there are no side walls.
float centeringError(const IrReadings &r, const WallView &w) {
  if (w.left && w.right) return (r.right - r.left) * 0.5f;
  if (w.left) return SIDE_TARGET_MM - r.left;
  if (w.right) return r.right - SIDE_TARGET_MM;
  return 0.0f;
}

MoveResult finish(MoveResult result) {
  motorsStop();
  return result;
}

MoveResult turnBy(float angle) {
  float goal = wrap180(gridHeading() - imuHeadingDeg()) + angle;
  float turnedSoFar = 0.0f, previous = imuHeadingDeg(), speed = 0.0f;
  startMove();
  uint32_t start = millis();
  int settled = 0;

  while (settled < 10) {
    float dt = controlStep();
    float heading = imuHeadingDeg();
    turnedSoFar += wrap180(heading - previous);
    previous = heading;

    float error = goal - turnedSoFar;
    settled = fabsf(error) < 2.0f ? settled + 1 : 0;

    float wanted = 0.0f;
    if (fabsf(error) >= 1.0f) {
      wanted = limit(TURN_GAIN * error, TURN_MAX);
      if (fabsf(wanted) < MIN_SPEED) wanted = copysignf(MIN_SPEED, error);
    }
    speed += limit(wanted - speed, cfg::ACCEL_MM_S2 * dt);
    wheelSpeedControl(speed, -speed, dt);

    if (!motorsHealthy()) return finish(MoveResult::Fault);
    if (millis() - start > 2000) return finish(MoveResult::Timeout);
  }
  return finish(MoveResult::Ok);
}

}  // namespace

MoveResult forward(uint8_t cells) {
  if (cells == 0) return MoveResult::Ok;

  float total = cells * cfg::CELL_MM;
  float target = gridHeading();
  float speed = 0.0f, steerOffset = 0.0f, stallMark = 0.0f;
  int tick = 0;
  bool frontWall = false;
  startMove();
  uint32_t start = millis(), stallTime = start;
  uint32_t timeout = 2000 + cells * 1500UL;

  while (total - travelled > 3.0f) {
    float dt = controlStep();

    if (tick++ % 4 == 0) {  // sensors are slower than the motor loop
      IrReadings r;
      if (!sightRead(r)) return finish(MoveResult::Fault);
      WallView w = sightWalls(r);
      steerOffset = limit(CENTER_GAIN * centeringError(r, w), MAX_STEER_DEG);
      frontWall = w.front;
      if (frontWall) {
        float toGo = (r.frontLeft + r.frontRight) * 0.5f - FRONT_STOP_MM;
        float remaining = total - travelled;
        if (toGo < remaining - cfg::CELL_MM * 0.5f)
          return finish(MoveResult::Blocked);
        if (remaining < cfg::CELL_MM * 0.5f) total = travelled + toGo;
      }
    }

    speed = profileSpeed(travelled, total, speed, cfg::MAX_SPEED_MM_S,
                         cfg::ACCEL_MM_S2, dt);
    float v = speed < MIN_SPEED ? MIN_SPEED : speed;
    float error = wrap180(target + steerOffset - imuHeadingDeg());
    float steer = headingPid.update(error, dt);
    wheelSpeedControl(v + steer, v - steer, dt);

    if (travelled - stallMark > 5.0f) {
      stallMark = travelled;
      stallTime = millis();
    }
    if (millis() - stallTime > 500) return finish(MoveResult::Stalled);
    if (millis() - start > timeout) return finish(MoveResult::Timeout);
    if (!motorsHealthy()) return finish(MoveResult::Fault);
  }

  motorsStop();
  if (frontWall) alignToFrontWall();
  return MoveResult::Ok;
}

MoveResult turnLeft() { return turnBy(-90.0f); }
MoveResult turnRight() { return turnBy(90.0f); }
MoveResult turnAround() { return turnBy(180.0f); }

void alignToFrontWall() {
  float target = gridHeading();
  startMove();
  uint32_t start = millis();

  while (millis() - start < 800) {
    float dt = controlStep();
    IrReadings r;
    if (!sightRead(r) || !sightWalls(r).front) break;

    float distance = (r.frontLeft + r.frontRight) * 0.5f - FRONT_STOP_MM;
    float skew = r.frontLeft - r.frontRight;
    if (fabsf(distance) < 2.0f && fabsf(skew) < 2.0f) {
      imuSetHeading(target);  // square to the wall: remove gyro drift
      break;
    }
    float v = limit(3.0f * distance, 80.0f);
    float turn = limit(3.0f * skew, 60.0f);
    wheelSpeedControl(v + turn, v - turn, dt);
  }
  motorsStop();
}

void emergencyStop() {
  motorsStop();
  leftPid.reset();
  rightPid.reset();
  headingPid.reset();
}