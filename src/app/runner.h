#pragma once
#include "brain/maze.h"
#include "brain/types.h"

bool exploreTo(Maze &m, Pose &pose, const Cell *goals, int n);
bool exploreAll(Maze &m, Pose &pose);
bool returnToStart(Maze &m, Pose &pose);  // ends facing north
bool speedRun(const Maze &m, Pose &pose);
