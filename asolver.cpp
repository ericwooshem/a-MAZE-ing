#include "asolver.h"
#include "priorityqueue.h"
#include <iostream>

std::vector<Location> ASolver::solve_maze(const Maze& maze) {
    // Treated as a 2D arrays with some index arithmetic, reducing memory consumption
    std::cout << "Solving with A*. ";
    int colSize = maze.get_cols();
    int rowSize = maze.get_rows();
    std::cout << "col = " << colSize << " row = " << rowSize << std::endl;
    bool *visited = new bool[rowSize * colSize];
    Location start = maze.get_start();
    Location finish = maze.get_finish();
    PriorityQueue next;
    if(predecessors != nullptr) {
        for(int row = 0; row < preRow; row++) {
            delete [] predecessors[row];
        }
        delete[] predecessors;
    }
    predecessors = new Location*[rowSize];
    if(predecessors != nullptr) {
        for(int row = 0; row < preRow; row++) {
            predecessors[row] = new Location[colSize];
        }
    }
    preCol = colSize;
    preRow = rowSize;
    // Used to keep priority >= 0. Negative should work
    int maxDistance = rowSize + colSize;
    next.add(Cell{start, nullptr, maxDistance - start.distanceTo(finish)});
    for(int i = 0; i <  colSize*rowSize; i++) visited[i] = false;
    visited[(start.row * colSize) + start.col] = true;
    while(!next.is_empty()) {
        Location tmpL = next.remove_next().loc;
        if(tmpL == finish) {
            std::cout << "Found finish" << std::endl;
            break;
        }
        // Definetly room for improvment
        // Goes to each side of the square and checks if it should explore it
        Location tmpC = tmpL;
        tmpC.col++;
        if(!maze.is_blocked(tmpC) && !visited[(tmpC.row * colSize) + tmpC.col]) {
        next.add(Cell{tmpC, nullptr, maxDistance - tmpC.distanceTo(finish)});
        predecessors[tmpC.row][tmpC.col] = tmpL; 
        visited[(tmpC.row * colSize) + tmpC.col] = true;
        }
        tmpC.row++;
        tmpC.col--;
        if(!maze.is_blocked(tmpC) && !visited[(tmpC.row * colSize) + tmpC.col]) {
        next.add(Cell{tmpC, nullptr, maxDistance - tmpC.distanceTo(finish)});
        predecessors[tmpC.row][tmpC.col] = tmpL; 
        visited[(tmpC.row * colSize) + tmpC.col] = true;
        }
        tmpC.col--;
        tmpC.row--;
        if(!maze.is_blocked(tmpC) && !visited[(tmpC.row * colSize) + tmpC.col]) {
        next.add(Cell{tmpC, nullptr, maxDistance - tmpC.distanceTo(finish)});
        predecessors[tmpC.row][tmpC.col] = tmpL; 
        visited[(tmpC.row * colSize) + tmpC.col] = true;
        }
        tmpC.row--;
        tmpC.col++;
        if(!maze.is_blocked(tmpC) && !visited[(tmpC.row * colSize) + tmpC.col]) {
        next.add(Cell{tmpC, nullptr, maxDistance - tmpC.distanceTo(finish)});
        predecessors[tmpC.row][tmpC.col] = tmpL; 
        visited[(tmpC.row * colSize) + tmpC.col] = true;
        }
    }
    if(!visited[(finish.row * colSize) + finish.col]){
        // Path not found
        std::cout << "No solution to return" << std::endl;
        return std::vector<Location>();
    } else{
        std::cout << "Tracing" << std::endl;
        return trace(finish, start);
    }



}

