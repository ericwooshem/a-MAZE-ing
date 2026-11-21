#include <iostream>
#include <cmath>
#include "bmplibwindows.h"

using namespace std;

// int main() {
//   unsigned char image[SIZE][SIZE];
//   unsigned char output[SIZE][SIZE];

//   readGSBMP("elephant.bmp", image);
  
//   for (int row = SIZE/4; row < 3*SIZE/4; row ++) {
//     for (int col = SIZE/4; col < 3*SIZE/4; col ++) {
//       int r = row - SIZE/4;
//       int c = col - SIZE/4;
//       r *= 2;
//       c *= 2;

//       output[r][c] = image[row][col];
//       output[r+1][c] = image[row][col];
//       output[r][c+1] = image[row][col];
//       output[r+1][c+1] = image[row][col];
//     }
//   }
//   // save to file
//   writeGSBMP("output.bmp", output);
//   return 0;
// }
