#ifndef BMPMAZEWRITER_H
#define BMPMAZEWRITER_H
#include "location.h"
#include <vector>
#include "maze.h"
class BmpMazeWriter {
  public:
    BmpMazeWriter(std::string file_name);
    ~BmpMazeWriter();
    void write_maze(const Maze& maze, const vector<Location>& solution) const;
};
#endif