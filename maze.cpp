#include "location.h"
#include "maze.h"
#include <iostream>
#include <vector>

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
  if (nr < 3 || nc < 3) {
    throw invalid_argument("Invalid maze dimensions!");
  }

  for (int y = 0; y < nr; y ++) {
    for (int x = 0; x < nc; x ++) {
      maze[y][x] = true;
    }
  }
  srand(seed);
  int r = (rand() % (nr-2)) + 1;
  int c = (rand() % (nc-2)) + 1;
  make_path(Location{r, c});

  bool top = (rand() % 2) == 1;

  if (top) {
    int s = (rand() % (nc-2)) + 1;
    for (int x = 0; x < nc; x ++) {
      int left = s - x;
      int right = s + x;
      if (left >= 0 && !maze[1][left]) {
        maze[0][left] = false;
        start = Location{0,left};
        break;
      } else if (right < nc && !maze[1][right]) {
        maze[0][right] = false;
        start = Location{0,right};
        break;
      }
    }

    int f = (rand() % (nc-2)) + 1;
    for (int x = 0; x < nc; x ++) {
      int left = f - x;
      int right = f + x;
      if (left >= 0 && !maze[nr-2][left]) {
        maze[nr-1][left] = false;
        finish = Location{nr-1,left};
        break;
      } else if (right < nc && !maze[nr-2][right]) {
        maze[nr-1][right] = false;
        finish = Location{nr-1,right};
        break;
      }
    }
  } else {
    int s = (rand() % (nr-2)) + 1;
    for (int y = 0; y < nr; y ++) {
      int up = s - y;
      int down = s + y;
      if (up >= 0 && !maze[up][1]) {
        maze[up][0] = false;
        start = Location{up,0};
        break;
      } else if (down < nr && !maze[down][1]) {
        maze[down][0] = false;
        start = Location{down,0};
        break;
      }
    }

    int f = (rand() % (nr-2)) + 1;
    for (int y = 0; y < nr; y ++) {
      int up = f - y;
      int down = f + y;
      if (up >= 0 && !maze[up][nc-2]) {
        maze[up][nc-1] = false;
        finish = Location{up,nc-1};
        break;
      } else if (down < nr && !maze[down][nc-2]) {
        maze[down][nc-1] = false;
        finish = Location{down,nc-1};
        break;
      }
    }
  }

  for (int y = 0; y < nr; y ++) {
    for (int x = 0; x < nc; x ++) {
      if(maze[y][x]) {
        cout << "\u2588";
      } else {
        if (y == 0 || x == 0) {
          cout << "S";
        } else if (y == nr-1 || x == nc-1) {
          cout << "F";
        } else {
          cout << " ";
        }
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
  return (n <= 1);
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

void Maze::make_path(Location l) {

  vector<Location> stack;

  stack.push_back(l);

  while (!stack.empty()) {
    Location loc = stack[stack.size() - 1]; stack.pop_back();

    if (!is_valid(loc)) {continue;}
    if (is_on_edge(loc)) {continue;}
    if (!is_blocked(loc)) {continue;}
    if (!valid_neighbors(loc)) {continue;}

    maze[loc.row][loc.col] = false;
    
    //NWSE
    Location neighbors[4] = {Location{loc.row-1, loc.col}, Location{loc.row, loc.col-1}, Location{loc.row+1, loc.col}, Location{loc.row, loc.col+1}};

    shuffle(neighbors, 4);

    for (int i = 0; i < 4; i ++) {
      stack.push_back(neighbors[i]);
    }
  }
}
