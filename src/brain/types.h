#pragma once
#include <stdint.h>

enum class Dir  : uint8_t { N, E, S, W };
enum class Wall : uint8_t { Unknown, Open, Present };
enum class Action : uint8_t { Forward, Left, Right, Around };

struct Cell { uint8_t x, y; };
struct Pose { uint8_t x, y; Dir heading; };
struct Command { Action action; uint8_t cells; };  // cells used by Forward

Dir turned(Dir d, Action a);
Pose advance(Pose p);  // one cell ahead
