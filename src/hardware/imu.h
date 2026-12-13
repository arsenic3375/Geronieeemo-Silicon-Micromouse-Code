#pragma once

bool imuBegin();
bool imuCalibrate();  // false if the robot moved
void imuUpdate(float dt);
float imuHeadingDeg();
void imuSetHeading(float deg);
