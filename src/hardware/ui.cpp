#include "hardware/ui.h"

#include <Arduino.h>

#include "config.h"

namespace {

constexpr uint8_t LED_ON = HIGH;  // TODO: LOW if the LEDs are wired to 3.3 V
constexpr uint32_t DEBOUNCE_MS = 20;

bool stable = false;      // debounced state, true = pressed
bool lastRaw = false;
bool pressedEvent = false;
uint32_t changedMs = 0;   // last time the raw input changed
uint32_t pressedMs = 0;   // when the debounced press began

void setLeds(bool green, bool yellow, bool red) {
  digitalWrite(cfg::PIN_LED_GREEN, green ? LED_ON : !LED_ON);
  digitalWrite(cfg::PIN_LED_YELLOW, yellow ? LED_ON : !LED_ON);
  digitalWrite(cfg::PIN_LED_RED, red ? LED_ON : !LED_ON);
}

void pollButton() {
  uint32_t now = millis();
  bool raw = digitalRead(cfg::PIN_BUTTON) == LOW;  // pulled up, pressed = low
  if (raw != lastRaw) {
    lastRaw = raw;
    changedMs = now;
  }
  if (raw != stable && now - changedMs >= DEBOUNCE_MS) {
    stable = raw;
    if (stable) {
      pressedEvent = true;
      pressedMs = now;
    }
  }
}

}  // namespace

void uiBegin() {
  pinMode(cfg::PIN_LED_GREEN, OUTPUT);
  pinMode(cfg::PIN_LED_YELLOW, OUTPUT);
  pinMode(cfg::PIN_LED_RED, OUTPUT);
  pinMode(cfg::PIN_BUTTON, INPUT_PULLUP);
  setLeds(false, false, false);
  stable = lastRaw = digitalRead(cfg::PIN_BUTTON) == LOW;
  pressedEvent = false;
  pressedMs = changedMs = millis();
}

void uiShowMode(uint8_t mode) {
  setLeds(mode & 1, mode & 2, mode & 4);
}

void uiShowError(uint8_t code) {
  setLeds(code & 1, code & 2, true);
}

bool uiButtonPressed() {
  pollButton();
  bool e = pressedEvent;
  pressedEvent = false;
  return e;
}

bool uiButtonHeld(uint32_t ms) {
  pollButton();
  return stable && millis() - pressedMs >= ms;
}
