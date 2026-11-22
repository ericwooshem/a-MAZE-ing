//To compile and run type g++ -g -Wall *.cpp  -o maze-generator && ./maze-generator

#include <iostream>
#include "maze.h"

using namespace std;

int main() {
  // unsigned char output[SIZE][SIZE];
  // srand(time(0));
  // for (int row = 0; row < SIZE; row ++) {
  //   for (int col = 0; col < SIZE; col ++) {
  //     output[row][col] = rand() % 256;
  //   }
  // }
  // // save to file
  // writeGSBMP("output.bmp", output);

  Maze m(17,41);
  m.regenerate_maze(time(0));
}

