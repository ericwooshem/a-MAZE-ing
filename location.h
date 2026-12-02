//Sourced from PR 3 (Maze Solver Sp25)

#ifndef LOCATION_H
#define LOCATION_H
#include <cmath>

struct Location {
   int row;
   int col;
   // Added helper function to determine weight
   double distanceTo(Location &rhs) {
      return abs(this->row) - rhs.row + abs(this->col - rhs.col);
   }
   bool operator==(Location &rhs) {
      return this->row == rhs.row && this->col == rhs.col;
   }
   bool operator!=(Location &rhs) {
      return this->row != rhs.row && this->col != rhs.col;
   }
};

#endif