#ifndef MAZESOLVER_H
#define MAZESOLVER_H
#include "location.h"
#include <vector>
#include "maze.h"
class MazeSolver {
public:
    MazeSolver();
    virtual ~MazeSolver();
    virtual std::vector<Location> solve_maze(const Maze& maze) = 0;
protected:
    int preRow, preCol;
    Location** predecessors;
    std::vector<Location> trace(Location end, Location start) const;
};
#endif