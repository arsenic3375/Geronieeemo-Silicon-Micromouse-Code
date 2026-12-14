#pragma once
#include <stdint.h>
#include <Arduino.h>
 
// Values marked TODO must match your robot.
namespace cfg {
 
// I2C addresses
constexpr uint8_t MOTORON_ADDR  = 0x10;
constexpr uint8_t TCA9534_ADDR  = 0x20;
constexpr uint8_t MAX11615_ADDR = 0x33;
constexpr uint8_t BMI160_ADDR   = 0x68;  // TODO: 0x68 or 0x69
 
// Motoron channels
constexpr uint8_t MOTOR_LEFT  = 1;  // TODO: verify on robot
constexpr uint8_t MOTOR_RIGHT = 2;  // TODO: verify on robot
 
// XIAO pins (from schematic)
constexpr int PIN_ENC_LEFT_A  = D0;
constexpr int PIN_ENC_LEFT_B  = D1;
constexpr int PIN_ENC_RIGHT_A = D2;
constexpr int PIN_ENC_RIGHT_B = D3;
constexpr int PIN_LED_GREEN   = D6;
constexpr int PIN_LED_YELLOW  = D7;
constexpr int PIN_LED_RED     = D8;
constexpr int PIN_IMU_INT     = D9;
constexpr int PIN_BATTERY     = D10;
constexpr int PIN_I2C_SDA     = D4;
constexpr int PIN_I2C_SCL     = D5;
constexpr int PIN_BUTTON      = 0;   // BOOT button on the XIAO (GPIO0)
constexpr uint32_t I2C_HZ     = 400000;
 
// IR sensors IR1..IR6: emitter = TCA9534 pin, receiver = MAX11615 input
constexpr uint8_t IR_COUNT = 6;
constexpr uint8_t IR_EMITTER_PIN[IR_COUNT] = {1, 2, 3, 4, 5, 6};
constexpr uint8_t IR_ADC_CHANNEL[IR_COUNT] = {1, 2, 3, 4, 5, 6};
 
// Battery sense: 100k over 33k
constexpr float BATTERY_DIVIDER   = 133.0f / 33.0f;
constexpr float BATTERY_MIN_VOLTS = 6.6f;  // 3.3 V per cell, two 1S cells
 
// Dimensions
constexpr uint8_t MAZE_SIZE     = 16;
constexpr float   CELL_MM       = 180.0f;
constexpr float   WHEEL_DIAM_MM = 32.0f;   // TODO
constexpr float   TICKS_PER_REV = 360.0f;  // TODO: counts per wheel turn
 
// Timing and limits
constexpr float    CONTROL_DT_S   = 0.005f;
constexpr uint32_t WATCHDOG_MS    = 250;
constexpr float    MAX_SPEED_MM_S = 300.0f;  // tune
constexpr float    ACCEL_MM_S2    = 800.0f;  // tune
 
}  // namespace cfg