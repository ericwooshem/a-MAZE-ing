#include "asolver.h"
#include "priorityqueue.h"


std::vector<Location> ASolver::solve_maze(const Maze& maze) {
    // Treated as a 2D arrays with some index arithmetic, reducing memory consumption
    int colSize = maze.get_cols();
    int rowSize = maze.get_rows();
    bool *visited = new bool[rowSize * colSize];
    Location start = maze.get_start();
    Location finish = maze.get_finish();
    PriorityQueue next;
    if(predecessors != nullptr) {
        for(int row = 0; row < preRow; row++) {
            delete [] predecessors[row];
        }
        delete[] predecessors;
        predecessors = nullptr;
    }
    preCol = colSize;
    preRow = rowSize;
    predecessors = new Location*[preRow];
    if(predecessors != nullptr) {
        for(int row = 0; row < preRow; row++) {
            predecessors[row] = new Location[preCol];
        }
    }
    next.add(Cell{start, 0, start.distanceTo(finish)});
    for(int i = 0; i <  colSize*rowSize; i++) visited[i] = false;
    visited[(start.row * colSize) + start.col] = true;
    while(!next.is_empty()) {
        Cell tmpCell = next.remove_next();
        Location tmpL = tmpCell.loc;
        int travelDist = tmpCell.steps;
        if(tmpL == finish) {
            break;
        }
        // Definetly room for improvment
        // Goes to each side of the square and checks if it should explore it
        Location tmpC = tmpL;
        tmpC.col++;
        if(tmpC.col < colSize && !maze.is_blocked(tmpC) && !visited[(tmpC.row * colSize) + tmpC.col]) {
        next.add(Cell{tmpC, travelDist+1, travelDist + 1 + tmpC.distanceTo(finish)});
        predecessors[tmpC.row][tmpC.col] = tmpL; 
        visited[(tmpC.row * colSize) + tmpC.col] = true;
        }
        tmpC.row++;
        tmpC.col--;
        if(tmpC.row < rowSize && !maze.is_blocked(tmpC) && !visited[(tmpC.row * colSize) + tmpC.col]) {
        next.add(Cell{tmpC, travelDist+1, travelDist + 1 + tmpC.distanceTo(finish)});
        predecessors[tmpC.row][tmpC.col] = tmpL; 
        visited[(tmpC.row * colSize) + tmpC.col] = true;
        }
        tmpC.col--;
        tmpC.row--;
        if(tmpC.col >= 0 && !maze.is_blocked(tmpC) && !visited[(tmpC.row * colSize) + tmpC.col]) {
        next.add(Cell{tmpC, travelDist+1, travelDist + 1 + tmpC.distanceTo(finish)});
        predecessors[tmpC.row][tmpC.col] = tmpL; 
        visited[(tmpC.row * colSize) + tmpC.col] = true;
        }
        tmpC.row--;
        tmpC.col++;
        if(tmpC.row >= 0 && !maze.is_blocked(tmpC) && !visited[(tmpC.row * colSize) + tmpC.col]) {
        next.add(Cell{tmpC, travelDist+1, travelDist + 1 + tmpC.distanceTo(finish)});
        predecessors[tmpC.row][tmpC.col] = tmpL; 
        visited[(tmpC.row * colSize) + tmpC.col] = true;
        }
    }
    if(!visited[(finish.row * colSize) + finish.col]){
        // Path not found
        delete [] visited;
        return std::vector<Location>();
    } else{
        delete [] visited;
        return trace(finish, start);
    }
}

