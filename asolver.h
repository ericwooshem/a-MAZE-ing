#ifndef ASOLVER_H
#define ASOLVER_H
#include "mazesolver.h"
class ASolver : public MazeSolver {
    std::vector<Location> solve_maze(const Maze& maze);
};

#endif
