#ifndef TXTMAZEWRITER_H
#define TXTMAZEWRITER_H
#include "location.h"
#include <vector>
#include "maze.h"
class TxtMazeWriter {
  public:
    TxtMazeWriter(std::string file_name);
    ~TxtMazeWriter();
    void write_maze(const Maze& maze, const vector<Location>& solution) const;
};
#endif