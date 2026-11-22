#ifndef MAZE_H
#define MAZE_H

#include "location.h"

class Maze {
  public:
    Maze(int numRows, int numCols);
    ~Maze();
    void regenerate_maze(unsigned int seed);
    bool is_blocked(Location loc) const;
    int get_rows() const;
    int get_cols() const;
    Location get_start() const;
    Location get_finish() const;

  private:
    bool** maze;
    int nr;
    int nc;
    Location start;
    Location finish;
    void make_path(Location loc); 
    bool is_on_edge(Location loc) const;
    bool is_valid(Location loc) const;
    bool valid_neighbors(Location loc) const;
};


#endif