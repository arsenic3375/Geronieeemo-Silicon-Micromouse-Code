#pragma once

// Heading in degrees, clockwise (right turn) positive. Not wrapped to ±180.
bool imuBegin();
bool imuCalibrate();  // keep the robot still ~1 s; false if it moved
void imuUpdate(float dt);  // call once per control tick
float imuHeadingDeg();
float imuRateDps();  // last turn rate, clockwise positive
void imuSetHeading(float deg);
