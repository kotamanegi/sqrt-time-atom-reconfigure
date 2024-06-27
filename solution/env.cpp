#pragma once

#include "bits/stdc++.h"
using namespace std;

typedef struct Environment
{
  int h;
  int w;
  vector<vector<int>> grid;
} Environment;

Environment input(istream &in)
{
  int h, w, spots;
  in >> h >> w >> spots;
  vector<vector<int>> grid(h, vector<int>(w, 0));
  for (int i = 0; i < spots; i++)
  {
    int x, y;
    in >> x >> y;
    grid[x][y] = 1;
  }
  return Environment{h, w, grid};
}
