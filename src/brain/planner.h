#pragma once
#include <stdint.h>
#include "brain/maze.h"

enum class Unknown { AsOpen, AsWall };

struct Path {  // declare static: too big for the stack
  bool found;
  uint32_t cost;
  int length;  // number of commands in steps
  Command steps[512];
};

void planPath(const Maze &m, Pose start, const Cell *goals, int n,
              Unknown policy, Path &out);
