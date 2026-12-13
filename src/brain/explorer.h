#pragma once
#include <stdint.h>
#include "brain/maze.h"

void recordWalls(Maze &m, Pose p, bool left, bool front, bool right);
Action chooseMove(const Maze &m, Pose p,
                  const uint16_t dist[Maze::SIZE][Maze::SIZE]);
bool explorationComplete(const Maze &m);
int findTargets(const Maze &m, Cell *out, int max);
