#pragma once

// Next target speed for a trapezoidal profile (mm, mm/s, mm/s^2, s).
float profileSpeed(float done, float total, float current,
                   float maxSpeed, float accel, float dt);
