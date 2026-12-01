#ifndef ASOLVER_H
#define ASOLVER_H
#include "mazesolver.h"
class ASolver : MazeSolver {
    virtual std::vector<Location> solve_maze(const Maze& maze);
};

#endif
