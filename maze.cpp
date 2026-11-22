#include "location.h"
#include "maze.h"
#include <iostream>

using namespace std;

Maze::Maze(int numRows, int numCols) : maze(), nr(numRows), nc(numCols), start({-1, -1}), finish({-1, -1}) 
{
  maze = new bool*[nr];
  for (int y = 0; y < nr; y ++) {
    maze[y] = new bool[nc];
  }
}

Maze::~Maze() {
  for (int y = 0; y < nr; y ++) {
    delete [] maze[y];
  }
  delete [] maze;
}

void Maze::regenerate_maze(unsigned int seed) {
  if (nr < 3 || nc < 3) {cerr << "Invalid maze dimensions!" << endl;}

  for (int y = 0; y < nr; y ++) {
    for (int x = 0; x < nc; x ++) {
      maze[y][x] = true;
    }
  }
  srand(seed);
  bool top = (rand() % 2) == 1;

  if (top) {
    int start = (rand() % (nc-2)) + 1;
    maze[0][start] = false;
    make_path(Location{1, start});

    int f = nc-start-1;
    for (int x = 0; x < nc; x ++) {
      if (valid_neighbors(Location{nr-1,f-x})) {
        maze[nr-1][f-x] = false;
        break;
      } else if (valid_neighbors(Location{nr-1,f+x})) {
        maze[nr-1][f+x] = false;
        break;
      }
    }
  } else {
    int start = (rand() % (nr-2)) + 1;
    maze[start][0] = false;
    make_path(Location{start, 1});
    maze[nr-start-1][nc-1] = false;

    int f = nr-start-1;
    for (int x = 0; x < nr; x ++) {
      if (valid_neighbors(Location{f-x,nc-1})) {
        maze[f-x][nc-1] = false;
        break;
      } else if (valid_neighbors(Location{f-x,nc-1})) {
        maze[f-x][nc-1] = false;
        break;
      }
    }
  }
  for (int y = 0; y < nr; y ++) {
    for (int x = 0; x < nc; x ++) {
      if(maze[y][x]) {
        cout << "\u2588";
      } else {
        cout << " ";
      }
    }
    cout << endl;
  }
}

bool Maze::is_blocked(Location loc) const {
  return is_valid(loc) && maze[loc.row][loc.col];
}
bool Maze::is_valid(Location loc) const {
  return loc.row >= 0 && loc.row < nr && loc.col >= 0 && loc.col < nc;
}
bool Maze::is_on_edge(Location loc) const {
  return is_valid(loc) && (loc.row == 0 || loc.row == nr-1 || loc.col == 0 || loc.col == nc-1);
}
bool Maze::valid_neighbors(Location loc) const {
  Location neighbors[4] = {Location{loc.row-1, loc.col}, Location{loc.row, loc.col-1}, Location{loc.row+1, loc.col}, Location{loc.row, loc.col+1}};
  int n = 0;
  for (int i = 0; i < 4; i ++) {
    if (is_valid(neighbors[i]) && !is_blocked(neighbors[i])) {
      n ++;
    }
  }
  return (n == 1);
}

int Maze::get_rows() const {
  return nr;
}

int Maze::get_cols() const {
  return nc;
}

Location Maze::get_start() const {
  return start;
}

Location Maze::get_finish() const {
  return finish;
}

//Fischer-Yates shuffle 
void shuffle(Location* arr, int n) {
  for (int i = n-1; i > 0; i --) {
    int j = rand() % (i + 1);
    Location tmp = arr[i];
    arr[i] = arr[j];
    arr[j] = tmp;
  } 
}

void Maze::make_path(Location loc) {
  if (!is_valid(loc)) {return;}
  if (is_on_edge(loc)) {return;}
  if (!is_blocked(loc)) {return;}
  if (!valid_neighbors(loc)) {return;}

  maze[loc.row][loc.col] = false;

  //NWSE
  Location neighbors[4] = {Location{loc.row-1, loc.col}, Location{loc.row, loc.col-1}, Location{loc.row+1, loc.col}, Location{loc.row, loc.col+1}};

  shuffle(neighbors, 4);

  for (int i = 0; i < 4; i ++) {
    make_path(neighbors[i]);
  }
}
