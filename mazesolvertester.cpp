#include "asolver.h"
#include "maze.h"
#include <iostream>
#include <vector>
#include "location.h"

#define ROWSIZE 10
#define COLSIZE 10

bool contains(std::vector<Location> arr, Location check) {
    for(Location element : arr) {
        if(element == check) return true;
    }
    return false;
}

void drawMaze(const Maze &maze, const std::vector<Location> solution, int rowSize, int colSize) {
    for(int row = 0; row < rowSize; row++) {
        for(int col = 0; col < colSize; col++) {
            Location current{row,col};
            if(contains(solution, current)) std::cout << '*';
            else {
                if(maze.is_blocked(current)) std::cout << '#';
                else std::cout << ' ';
            }
        }
        std::cout << std::endl;
    }
}

int main(void) {
    std::cout << "Performing test on A* Algorithm" << std::endl;
    Maze maze(ROWSIZE,COLSIZE);
    maze.regenerate_maze(0);
    MazeSolver *solver = new ASolver();
    std::vector<Location> solution = solver->solve_maze(maze);
    if(solution.empty()) std::cout << "No solution found." << std::endl;
    else {
        drawMaze(maze, solution, ROWSIZE, COLSIZE);
    }
    return 0;
}