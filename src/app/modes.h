#pragma once

enum class Mode { Idle, Calibrate, Explore, SpeedRun, Error };

void modesBegin();   // init hardware, load map
void modesUpdate();  // state machine
