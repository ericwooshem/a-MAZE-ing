#include "mazewriter.h"
#include <vector>
#include "maze.h"
#include <fstream>
#include <iostream>

using namespace std;

MazeWriter::MazeWriter(std::string file_name) : name(file_name) {}

MazeWriter::~MazeWriter() {}
void MazeWriter::write_maze(const Maze& maze, const vector<Location>& solution) const {
  ofstream file(name);
  ofstream sol_file("solution_" + name);

  if (file.fail() || sol_file.fail()) {
    throw runtime_error("Failed to open " + name);
  }
  int rows = maze.get_rows();
  int cols = maze.get_cols();
  file << rows << " " << cols << endl;
  sol_file << rows << " " << cols << endl;

  unsigned char** out = generate_array(maze, 'S', 'F', '#', ' ');

  for (int i = 0; i < rows; i ++) {
    for (int j = 0; j < cols; j ++) {
      file << out[i][j];
    }
    file << endl;
  }

  mark_solution(out, solution, '*', ' ');

  for (int i = 0; i < rows; i ++) {
    for (int j = 0; j < cols; j ++) {
      sol_file << out[i][j];
    }
    sol_file << endl;
  }

  delete_array(out, rows);

}
unsigned char** MazeWriter::generate_array(const Maze& maze, const unsigned char start, const unsigned char finish, const unsigned char wall, const unsigned char space) const {
  int rows = maze.get_rows();
  int cols = maze.get_cols();

  unsigned char** res = new unsigned char*[rows];
  for (int i = 0; i < rows; i ++) {
    res[i] = new unsigned char[cols];

    for (int j = 0; j < cols; j ++) {
      Location loc{i, j};
      if (maze.get_start() == loc) {
        res[i][j] = start;
      } else if (maze.get_finish() == loc) {
        res[i][j] = finish;
      } else if (maze.is_blocked(loc)) {
        res[i][j] = wall;
      } else {
        res[i][j] = space;
      }
    }
  }
  return res;
}

void MazeWriter::mark_solution(unsigned char** arr, const vector<Location>& solution, const unsigned char sol, const unsigned char space) const {
  for (size_t i = 0; i < solution.size(); i ++) {
    int row = solution[i].row;
    int col = solution[i].col;
    if (arr[row][col] == space) {
      arr[row][col] = sol;
    }
  }
}

void MazeWriter::delete_array(unsigned char** arr, int rows) const {
  for (int i = 0; i < rows; i ++) {
    delete [] arr[i];
  }
  delete [] arr;
}