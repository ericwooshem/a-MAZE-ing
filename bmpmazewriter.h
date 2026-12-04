#ifndef BMPMAZEWRITER_H
#define BMPMAZEWRITER_H
#include "location.h"
#include <vector>
#include <string>
#include "maze.h"
#include "mazewriter.h"

class BmpMazeWriter : public MazeWriter {
  public:
    BmpMazeWriter(std::string file_name);
    ~BmpMazeWriter();
    void write_maze(const Maze& maze, const std::vector<Location>& solution) const;
};
#endif