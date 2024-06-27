#include "bits/stdc++.h"
#include "env.cpp"
#include "state.cpp"
#include "random.cpp"

using namespace std;
#define REP(a, b) for (int a = 0; a < b; ++a)

State right_move(Environment env, State state)
{
  const int n = env.h;
  const int l = n / sqrt(2) - 1;
  const int right_limit = n - ((n - l) / 2);

  vector<Move> ans = state.placement;
  vector<vector<int>> grids = simulate(env, state).grid;
  for (int y = 1; y < right_limit; ++y)
  {
    Move target;
    for (int j = 0; j < y; ++j)
    {
      target.old_y.push_back(j);
      target.new_y.push_back(j + 1);
    }
    for (int x = 0; x < n; ++x)
    {
      if (grids[x][y] == 0)
      {
        target.old_x.push_back(x);
        target.new_x.push_back(x);
      }
    }
    ans.push_back(target);
  }

  return State{ans};
}

State left_move(Environment env, State state)
{
  const int n = env.h;
  const int l = n / sqrt(2) - 1;
  const int left_limit = (n - l) / 2;

  vector<Move> ans = state.placement;
  vector<vector<int>> grids = simulate(env, state).grid;
  for (int y = n - 2; y >= left_limit; --y)
  {
    Move target;
    for (int j = n - 1; j > y; --j)
    {
      target.old_y.push_back(j);
      target.new_y.push_back(j - 1);
    }
    for (int x = 0; x < n; ++x)
    {
      if (grids[x][y] == 0)
      {
        target.old_x.push_back(x);
        target.new_x.push_back(x);
      }
    }
    ans.push_back(target);
  }

  return State{ans};
}

State tetrize(Environment env, State state)
{
  const int n = env.h;
  const int l = n / sqrt(2) - 1;
  vector<int> places;
  for (int i = 0; i < l; ++i)
  {
    places.push_back(i + (n - l) / 2);
  }
  vector<vector<int>> grids = simulate(env, state).grid;
  vector<vector<int>> target_grid(n, vector<int>(n, 0));

  int global_itr = 0;
  for (int x = 0; x < n; ++x)
  {
    int cnt = 0;
    for (int j = 0; j < places.size(); ++j)
    {
      int y = places[j];
      cnt += grids[x][y];
    }
    for (int j = 0; j < cnt; ++j)
    {
      target_grid[x][places[global_itr]] = 1;
      global_itr = (global_itr + 1) % l;
    }
  }

  vector<Move> ans = state.placement;
  for (int j = 0; j < places.size(); ++j)
  {
    Move target;
    for (int y = places[j] + 1; y < n; ++y)
    {
      target.old_y.push_back(y - 1);
      target.new_y.push_back(y);
    }
    for (int x = 0; x < n; ++x)
    {
      if (target_grid[x][places[j]] == 0)
      {
        target.old_x.push_back(x);
        target.new_x.push_back(x);
      }
    }
    ans.push_back(target);
  }
  return State{ans};
}

State down_move(Environment env, State state)
{
  const int n = env.h;
  const int l = n / sqrt(2) - 1;
  const int down_limit = n - (n - l) / 2;

  vector<Move> ans = state.placement;
  vector<vector<int>> grids = simulate(env, state).grid;
  for (int x = 1; x < n; ++x)
  {
    Move target;
    for (int i = 0; i < x; ++i)
    {
      target.old_x.push_back(i);
      target.new_x.push_back(i + 1);
    }
    for (int y = 0; y < n; ++y)
    {
      if (grids[x][y] == 0)
      {
        target.old_y.push_back(y);
        target.new_y.push_back(y);
      }
    }
    ans.push_back(target);
  }
  return State{ans};
}

int proposed(istream &in, ostream &out)
{
  Environment env = input(in);
  State solution = right_move(env, State{{}});
  solution = left_move(env, solution);
  solution = tetrize(env, solution);
  solution = down_move(env, solution);
  output(out, solution);
  return 0;
}
