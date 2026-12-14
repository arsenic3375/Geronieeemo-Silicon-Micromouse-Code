#include "hardware/sight.h"

#include <Arduino.h>
#include <math.h>

#include "hardware/max11615.h"
#include "hardware/tca9534.h"

static_assert(cfg::IR_COUNT == 6, "SLOT and K below list six sensors");

namespace {

// Which sensor IR1..IR6 looks where. TODO: check against the board.
enum Slot { LEFT, LEFT_DIAG, FRONT_LEFT, FRONT_RIGHT, RIGHT_DIAG, RIGHT };
constexpr Slot SLOT[cfg::IR_COUNT] = {LEFT, LEFT_DIAG, FRONT_LEFT,
                                      FRONT_RIGHT, RIGHT_DIAG, RIGHT};

constexpr bool EMITTER_ON = true;  // TODO: false if emitters are active-low
constexpr uint32_t SETTLE_US = 50;  // TODO: receiver rise time, tune on robot

// Reflected light falls off with distance squared, so
// mm = K / sqrt(lit - ambient). TODO: calibrate each sensor:
// K = known_mm * sqrt(lit - ambient), from sightReadRaw at a known distance.
constexpr float K[cfg::IR_COUNT] = {2000, 2000, 2000, 2000, 2000, 2000};
constexpr float MAX_MM = 300.0f;  // reported when nothing is seen

constexpr float SIDE_WALL_MM  = 90.0f;   // TODO: tune
constexpr float FRONT_WALL_MM = 160.0f;  // TODO: tune

uint8_t emitterMask() {
  uint8_t m = 0;
  for (uint8_t p : cfg::IR_EMITTER_PIN) m |= 1 << p;
  return m;
}

uint8_t emittersOff() { return EMITTER_ON ? 0x00 : emitterMask(); }

uint8_t emitterOnly(int i) {
  uint8_t bit = 1 << cfg::IR_EMITTER_PIN[i];
  return EMITTER_ON ? bit : (emitterMask() & ~bit);
}

float toMm(int i, uint16_t ambient, uint16_t lit) {
  float signal = (float)lit - (float)ambient;
  if (signal < 1.0f) return MAX_MM;
  float mm = K[i] / sqrtf(signal);
  return mm > MAX_MM ? MAX_MM : mm;
}

}  // namespace

bool sightBegin() {
  if (!adcBegin()) return false;
  return expanderBegin(emitterMask(), emittersOff());
}

bool sightReadRaw(uint16_t ambient[cfg::IR_COUNT],
                  uint16_t lit[cfg::IR_COUNT]) {
  bool ok = true;
  for (int i = 0; i < cfg::IR_COUNT && ok; i++) {
    uint8_t ch = cfg::IR_ADC_CHANNEL[i];
    ok = adcRead(ch, ambient[i]) && expanderWriteAll(emitterOnly(i));
    if (!ok) break;
    delayMicroseconds(SETTLE_US);
    ok = adcRead(ch, lit[i]) && expanderWriteAll(emittersOff());
  }
  if (!ok) expanderWriteAll(emittersOff());  // never leave an emitter on
  return ok;
}

bool sightRead(IrReadings &out) {
  uint16_t ambient[cfg::IR_COUNT], lit[cfg::IR_COUNT];
  if (!sightReadRaw(ambient, lit)) return false;
  float mm[6];
  for (int i = 0; i < cfg::IR_COUNT; i++)
    mm[SLOT[i]] = toMm(i, ambient[i], lit[i]);
  out = {mm[LEFT],        mm[LEFT_DIAG],  mm[FRONT_LEFT],
         mm[FRONT_RIGHT], mm[RIGHT_DIAG], mm[RIGHT]};
  return true;
}

WallView sightWalls(const IrReadings &r) {
  return {r.left < SIDE_WALL_MM,
          (r.frontLeft + r.frontRight) * 0.5f < FRONT_WALL_MM,
          r.right < SIDE_WALL_MM};
}
