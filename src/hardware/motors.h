#pragma once

bool motorsBegin();  // reinit, clear reset flag, set timeout
void motorsSet(int left, int right);
void motorsStop();
bool motorsHealthy();
