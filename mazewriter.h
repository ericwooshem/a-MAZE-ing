#ifndef MAZEWRITER_H
#define MAZEWRITER_H
#include "location.h"
#include <vector>
#include "maze.h"
#include <string>

class MazeWriter {
  public:
    MazeWriter(std::string file_name);
    virtual ~MazeWriter();
    virtual void write_maze(const Maze& maze, const std::vector<Location>& solution) const;
  protected:
    unsigned char** generate_array(const Maze& maze, const unsigned char start, const unsigned char finish, const unsigned char wall, const unsigned char space) const;
    void mark_solution(unsigned char** arr, const std::vector<Location>& solution, const unsigned char sol, const unsigned char space) const;
    void delete_array(unsigned char** arr, int rows) const;
    std::string name;
};
#endif