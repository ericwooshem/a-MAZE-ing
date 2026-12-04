#include "bmpmazewriter.h"
#include "bmplib.h"
#include <vector>
#include <string>
#include "maze.h"
#include <stdexcept>

using namespace std;

BmpMazeWriter::BmpMazeWriter(string file_name) : MazeWriter(file_name) {
  if (file_name.find(".bmp") == string::npos) {
    throw invalid_argument("File is not type bmp!");
  }
}
BmpMazeWriter::~BmpMazeWriter() {}
void BmpMazeWriter::write_maze(const Maze& maze, const vector<Location>& solution) const {
  int rows = maze.get_rows();
  int cols = maze.get_cols();

  unsigned char** out = generate_array(maze, 255, 255, 0, 255);

  writeGSBMP(name.c_str(), out, rows, cols);

  mark_solution(out, solution, 128, 255);

  writeGSBMP(("solution_" + name).c_str(), out, rows, cols);

  delete_array(out, rows);
}
