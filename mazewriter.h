#ifndef MAZEWRITER_H
#define MAZEWRITER_H
#include "location.h"
#include <vector>
#include "maze.h"
class MazeWriter {
  public:
    MazeWriter(std::string file_name);
    ~MazeWriter();
    virtual void write_maze(const Maze& maze, const vector<Location>& solution) const = 0;
  private:
    std::string name;
};
#endif