#pragma once
#include <stddef.h>
#include <stdint.h>

// Shared I2C bus. Only used by drivers inside src/hardware/.
bool busBegin();  // safe to call more than once
bool busWrite(uint8_t addr, const uint8_t *data, size_t n);
bool busWriteReg(uint8_t addr, uint8_t reg, uint8_t value);
bool busRead(uint8_t addr, uint8_t *data, size_t n);
bool busReadRegs(uint8_t addr, uint8_t reg, uint8_t *data, size_t n);
