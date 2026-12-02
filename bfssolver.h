#ifndef BFSSOLVER_H
#define BFSSOLVER_H
#include "mazesolver.h"
class BFSSolver : MazeSolver {
    std::vector<Location> solve_maze(const Maze& maze);
};

#endif
