#include "mazesolver.h"

MazeSolver::MazeSolver() {predecessors = nullptr;}

std::vector<Location> MazeSolver::trace(Location end, Location start) const{
    if(predecessors == nullptr) return std::vector<Location>();
    std::vector<Location> path;
    Location current = end;
    while(current != start) {
        path.push_back(current);
        current = predecessors[current.row][current.col];
    }
    path.push_back(current);
    return path;
}

MazeSolver::~MazeSolver() {
    if(predecessors != nullptr) {
        for(int row = 0; row < preRow; row++) {
            delete [] predecessors[row];
        }
        delete[] predecessors;
    }
}