#include "location.h"
#include "maze.h"
#include <iostream>

using namespace std;

Maze::Maze(int numRows, int numCols) : maze(), nr(numRows), nc(numCols), start({-1, -1}), finish({-1, -1}) 
{
  maze = new bool*[nr];
  for (int y = 0; y < nr; y ++) {
    maze[y] = new bool[nc];
  }
}

Maze::~Maze() {
  for (int y = 0; y < nr; y ++) {
    delete [] maze[y];
  }
  delete [] maze;
}

void Maze::regenerate_maze(long long seed) {
  if (nr < 3 || nc < 3) {cerr << "Invalid maze dimensions!" << endl;}



}

bool Maze::is_blocked(Location loc) const {
  return loc.row >= 0 && loc.row < nr && loc.col >= 0 && loc.col < nc && maze[loc.row][loc.col];
}

int Maze::get_rows() const {
  return nr;
}

int Maze::get_cols() const {
  return nc;
}

Location Maze::get_start() const {
  return start;
}

Location Maze::get_finish() const {
  return finish;
}

void Maze::makePath(Location loc) {
  
}