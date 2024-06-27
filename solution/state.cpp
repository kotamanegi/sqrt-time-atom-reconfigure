#pragma once

#include <vector>
#include <stdexcept>
#include "env.cpp"

using namespace std;

typedef struct Move
{
  vector<int> old_x;
  vector<int> old_y;
  vector<int> new_x;
  vector<int> new_y;
} Move;

typedef struct State
{
  vector<Move> placement;
} State;

Environment simulate(Environment env, State state)
{
  vector<vector<int>> grid = env.grid;
  for (auto move : state.placement)
  {
    vector<vector<int>> new_grid(env.h, vector<int>(env.w, 0));
    for (int i = 0; i < move.old_x.size(); ++i)
    {
      for (int j = 0; j < move.old_y.size(); ++j)
      {
        if (move.new_x[i] != env.h)
        {
          new_grid[move.new_x[i]][move.new_y[j]] += grid[move.old_x[i]][move.old_y[j]];
        }
        grid[move.old_x[i]][move.old_y[j]] = 0;
      }
    }
    for (int i = 0; i < env.h; ++i)
    {
      for (int j = 0; j < env.w; ++j)
      {
        grid[i][j] += new_grid[i][j];
        if (grid[i][j] > 1)
        {
          throw runtime_error("Wrong move: multiple atoms in the same cell.");
        }
      }
    }
  }
  return Environment{env.h, env.w, grid};
}

void output(ostream &out, State solutions)
{
  vector<Move> solution = solutions.placement;
  out << solution.size() << endl;
  for (auto x : solution)
  {
    // jagged array
    // old_x
    out << x.old_x.size();
    for (int i = 0; i < x.old_x.size(); ++i)
    {
      out << " " << x.old_x[i];
    }
    out << endl;
    // old_y
    out << x.old_y.size();
    for (int i = 0; i < x.old_y.size(); ++i)
    {
      out << " " << x.old_y[i];
    }
    out << endl;
    // new_x
    out << x.new_x.size();
    for (int i = 0; i < x.new_x.size(); ++i)
    {
      out << " " << x.new_x[i];
    }
    out << endl;
    // new_y
    out << x.new_y.size();
    for (int i = 0; i < x.new_y.size(); ++i)
    {
      out << " " << x.new_y[i];
    }
    out << endl;
  }
}
