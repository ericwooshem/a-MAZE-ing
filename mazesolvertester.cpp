// #include "asolver.h"
// #include "bfssolver.h"
// #include "maze.h"
// #include <iostream>
// #include <vector>
// #include "location.h"
// #include <chrono>

// #define START 501
// #define END 502
// #define SEEDS 1

// bool contains(std::vector<Location> arr, Location check) {
//     for(Location element : arr) {
//         if(element == check) return true;
//     }
//     return false;
// }

// void drawMaze(const Maze &maze, const std::vector<Location> solution, int rowSize, int colSize) {
//     for(int row = 0; row < rowSize; row++) {
//         for(int col = 0; col < colSize; col++) {
//             Location current{row,col};
//             if(contains(solution, current)) std::cout << '*';
//             else {
//                 if(maze.is_blocked(current)) std::cout << "\u2588";
//                 else std::cout << ' ';
//             }
//         }
//         std::cout << std::endl;
//     }
// }

// int main(void) {
//     for(int i = START; i < END; i++) {
//         std::cout << "Maze size: " << i << "x" << i << std::endl;
//         for(int seed = 0; seed < SEEDS; seed++) {
//             std::cout << "Seed: " << seed << std::endl;
//             Maze maze(i,i);
//             maze.regenerate_maze(seed);
//             MazeSolver *Asolver = new ASolver();
//             MazeSolver *Bsolver = new BFSSolver();
//             std::cout << "Performing test on A* Algorithm" << std::endl;
//             std::chrono::steady_clock::time_point start = std::chrono::high_resolution_clock::now();
//             std::vector<Location> solution = Asolver->solve_maze(maze);
//             std::chrono::steady_clock::time_point end = std::chrono::high_resolution_clock::now();
//             std::chrono::microseconds duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
//             std::cout << "Took " << duration.count() << " micro seconds" << std::endl;
//             if(solution.empty()) std::cout << "No solution found." << std::endl;
//             else {
//                 drawMaze(maze, solution, i, i);
//             }
//             std::cout << "Performing test on BFS Algorithm" << std::endl;
//             std::chrono::steady_clock::time_point startB = std::chrono::high_resolution_clock::now();
//             solution = Bsolver->solve_maze(maze);
//             std::chrono::steady_clock::time_point endB = std::chrono::high_resolution_clock::now();
//             std::chrono::microseconds durationB = std::chrono::duration_cast<std::chrono::microseconds>(endB - startB);
//             std::cout << "Took " << durationB.count() << " micro seconds" << std::endl;
//             if(solution.empty()) std::cout << "No solution found." << std::endl;
//             else {
//                 drawMaze(maze, solution, i, i);
//             }
//             delete Asolver;
//             delete Bsolver;
//         }

//     }
    
//     return 0;
// }