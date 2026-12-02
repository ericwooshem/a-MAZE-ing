#include "mazesolver.h"
#include <iostream>

MazeSolver::MazeSolver() {predecessors = nullptr;}

std::vector<Location> MazeSolver::trace(Location end, Location start) const{
    if(predecessors == nullptr) return std::vector<Location>();
    std::cout << "Begining tracing work" << std::endl;
    std::vector<Location> path;
    Location current = end;
    std::cout << "Start = " << start.row << " " << start.col << std::endl;
    std::cout << "end = " << end.row << " " << end.col << std::endl;
    while(current != start) {
        std::cout << "Pushing row: " << current.row << " col: " << current.col << std::endl;
        path.push_back(current);
        current = predecessors[current.row][current.col];
    }
    std::cout << "Returning path" << std::endl;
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