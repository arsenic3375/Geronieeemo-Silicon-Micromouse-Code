#pragma once

struct Pid {
  float kp, ki, kd, outLimit;
  float integral = 0, previous = 0;

  Pid(float p, float i, float d, float limit)
      : kp(p), ki(i), kd(d), outLimit(limit) {}

  float update(float error, float dt);  // includes anti-windup
  void reset();
};
