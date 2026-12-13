#pragma once
#include <stdint.h>

// Values marked TODO must match your robot.
namespace cfg {
// I2C addresses (check your wiring)
constexpr uint8_t MOTORON_ADDR  = 0x10;
constexpr uint8_t TCA9534_ADDR  = 0x20;  // TODO
constexpr uint8_t MAX11615_ADDR = 0x33;
constexpr uint8_t BMI160_ADDR   = 0x68;  // TODO: 0x68 or 0x69

// Pins (TODO: -1 means not set)
constexpr int PIN_ENC_LEFT_A  = -1;
constexpr int PIN_ENC_LEFT_B  = -1;
constexpr int PIN_ENC_RIGHT_A = -1;
constexpr int PIN_ENC_RIGHT_B = -1;
constexpr int PIN_BUTTON      = -1;
constexpr int PIN_LED         = -1;
constexpr int PIN_BATTERY     = -1;

// Dimensions
constexpr uint8_t MAZE_SIZE       = 16;
constexpr float   CELL_MM         = 180.0f;
constexpr float   WHEEL_DIAM_MM   = 32.0f;   // TODO
constexpr float   TICKS_PER_REV   = 360.0f;  // TODO

// Timing and limits
constexpr float    CONTROL_DT_S        = 0.005f;
constexpr uint32_t WATCHDOG_MS         = 250;
constexpr float    BATTERY_MIN_VOLTS   = 6.6f;    // TODO
constexpr float    MAX_SPEED_MM_S      = 300.0f;  // tune
constexpr float    ACCEL_MM_S2         = 800.0f;  // tune
}
