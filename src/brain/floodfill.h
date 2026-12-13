#pragma once
#include <stdint.h>
#include "brain/maze.h"

void floodFill(const Maze &m, const Cell *goals, int n,
               uint16_t dist[Maze::SIZE][Maze::SIZE]);
