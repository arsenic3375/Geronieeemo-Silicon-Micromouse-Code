#pragma once
#include <stdint.h>
#include "brain/types.h"

class Maze {
public:
  static const int SIZE = 16;
  static const int SERIALIZED_SIZE = 288;  // 256 wall bytes + 32 visited

  void reset();  // outer walls + start cell walls
  Wall wall(Cell c, Dir d) const;
  void setWall(Cell c, Dir d, Wall w);  // updates the neighbor too
  void markVisited(Cell c);
  bool visited(Cell c) const;
  void serialize(uint8_t *out) const;
  bool deserialize(const uint8_t *in);

private:
  Wall walls_[SIZE][SIZE][4];
  bool visited_[SIZE][SIZE];
};
