#pragma once

#include <vector>
#include <stdexcept>
#include "library/io/env.cpp"
#include "library/io/state.cpp"
#include "nlohmann/json.hpp"
using json = nlohmann::json;

using namespace std;

Environment simulate(Environment env, State state)
{
  vector<vector<int>> grid = env.grid;
  int counter = 0;
  for (auto move : state.placement)
  {
    vector<vector<int>> new_grid(env.h, vector<int>(env.w, 0));
    for (int i = 0; i < move.old_row.size(); ++i)
    {
      for (int j = 0; j < move.old_col.size(); ++j)
      {
        new_grid[move.new_row[i]][move.new_col[j]] += grid[move.old_row[i]][move.old_col[j]];
        grid[move.old_row[i]][move.old_col[j]] = 0;
      }
    }
    for (int i = 0; i < env.h; ++i)
    {
      for (int j = 0; j < env.w; ++j)
      {
        grid[i][j] += new_grid[i][j];
      }
    }
    for (int i = 0; i < env.h; ++i)
    {
      for (int j = 0; j < env.w; ++j)
      {
        if (grid[i][j] > 1)
        {
          throw runtime_error("Wrong move: multiple atoms in the same cell.");
        }
      }
    }
  }
  return Environment{env.h, env.w, grid};
}
