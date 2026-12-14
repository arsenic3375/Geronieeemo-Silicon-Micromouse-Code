#include "hardware/encoders.h"

#include <Arduino.h>
#include "soc/gpio_reg.h"

#include "config.h"

namespace {

// TODO: set to -1 for a wheel that counts down when driving forward
// (test/test_encoders shows it). Mirrored motors usually need one of them.
constexpr int8_t LEFT_SIGN  = 1;
constexpr int8_t RIGHT_SIGN = 1;

constexpr float MM_PER_TICK = PI * cfg::WHEEL_DIAM_MM / cfg::TICKS_PER_REV;

static_assert(cfg::PIN_ENC_LEFT_A < 32 && cfg::PIN_ENC_LEFT_B < 32 &&
              cfg::PIN_ENC_RIGHT_A < 32 && cfg::PIN_ENC_RIGHT_B < 32,
              "the ISR reads GPIO_IN_REG, which covers GPIO 0-31 only");

struct Wheel {
  uint8_t pinA, pinB;
  volatile int32_t count;
  volatile uint8_t state;  // (A << 1) | B
};

DRAM_ATTR Wheel wheels[2] = {
    {cfg::PIN_ENC_LEFT_A, cfg::PIN_ENC_LEFT_B, 0, 0},
    {cfg::PIN_ENC_RIGHT_A, cfg::PIN_ENC_RIGHT_B, 0, 0},
};

// Count change for (previous state << 2) | new state. Invalid jumps count 0.
DRAM_ATTR const int8_t STEP[16] = {0, -1, 1, 0, 1, 0, 0, -1,
                                   -1, 0, 0, 1, 0, 1, -1, 0};

portMUX_TYPE mux = portMUX_INITIALIZER_UNLOCKED;

uint8_t readPins(const Wheel &w) {
  return (digitalRead(w.pinA) << 1) | digitalRead(w.pinB);
}

// Runs on every edge of A or B: all four edges count (x4 decoding).
void IRAM_ATTR onEdge(void *arg) {
  Wheel *w = static_cast<Wheel *>(arg);
  uint32_t in = REG_READ(GPIO_IN_REG);
  uint8_t s = (((in >> w->pinA) & 1) << 1) | ((in >> w->pinB) & 1);
  portENTER_CRITICAL_ISR(&mux);
  w->count += STEP[(w->state << 2) | s];
  w->state = s;
  portEXIT_CRITICAL_ISR(&mux);
}

}  // namespace

void encodersBegin() {
  for (Wheel &w : wheels) {
    pinMode(w.pinA, INPUT_PULLUP);
    pinMode(w.pinB, INPUT_PULLUP);
    w.state = readPins(w);
    attachInterruptArg(w.pinA, onEdge, &w, CHANGE);
    attachInterruptArg(w.pinB, onEdge, &w, CHANGE);
  }
  encodersReset();
}

void encodersReset() {
  portENTER_CRITICAL(&mux);
  wheels[0].count = 0;
  wheels[1].count = 0;
  portEXIT_CRITICAL(&mux);
}

void encodersRead(int32_t &left, int32_t &right) {
  portENTER_CRITICAL(&mux);
  int32_t l = wheels[0].count, r = wheels[1].count;
  portEXIT_CRITICAL(&mux);
  left = LEFT_SIGN * l;
  right = RIGHT_SIGN * r;
}

void encodersReadMm(float &left, float &right) {
  int32_t l, r;
  encodersRead(l, r);
  left = l * MM_PER_TICK;
  right = r * MM_PER_TICK;
}
