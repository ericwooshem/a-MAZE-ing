#include "asolver.h"
#include "bfssolver.h"
#include "maze.h"
#include <iostream>
#include <vector>
#include "location.h"
#include "mazewriter.h"
#include "bmpmazewriter.h"
#include <chrono>
#include <stdexcept>


using namespace std;

int main(int argc, char* argv[]) {

  if (argc < 4) {
    throw invalid_argument("Please provide the maze dimensions, output file name, and an optional seed!");
  }
  Maze maze(atoi(argv[1]), atoi(argv[2]));
  cout << "Generating " << maze.get_rows() << " rows by " << maze.get_cols() << " columns maze..." << endl;

  auto gen_start = chrono::high_resolution_clock::now();
  if (argc >= 5) {
    maze.regenerate_maze(atoi(argv[4]));
  } else {
    maze.regenerate_maze(time(0));
  } 
  auto gen_end = chrono::high_resolution_clock::now();
  chrono::microseconds gen_dur = chrono::duration_cast<chrono::microseconds>(gen_end - gen_start);
  cout << "Maze generated in " << gen_dur.count() << " microseconds. Solving maze..." << endl;

  MazeSolver* solver = nullptr;
  string algorithm;
  if (maze.get_rows() * maze.get_cols() <= 192 * 192) {
    solver = new ASolver();
    algorithm = "A-Star";
  } else {
    solver = new BFSSolver();
    algorithm = "Breadth-First Search";
  }

  auto solve_start = chrono::high_resolution_clock::now();
  vector<Location> solution = solver->solve_maze(maze);
  auto solve_end = chrono::high_resolution_clock::now();
  chrono::microseconds solve_dur = chrono::duration_cast<chrono::microseconds>(solve_end - solve_start);
  
  cout << "Solved using " << algorithm << " in " << solve_dur.count() << " microseconds. Writing to " << argv[3] << " ..." << endl;

  delete solver;

  string name(argv[3]);

  
  try {
    BmpMazeWriter w(name);
    w.write_maze(maze, solution);
  } catch (invalid_argument& ex) {
    MazeWriter w(name);
    w.write_maze(maze, solution);
  }

  return 0;
}

