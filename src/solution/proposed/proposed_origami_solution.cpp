
#pragma once

#include "bits/stdc++.h"
#include "library/io/env.cpp"
#include "library/io/state.cpp"
#include "library/logger/logger.cpp"
#include "solution/proposed/proposed_core.cpp"

using namespace std;
#define REP(a, b) for (int a = 0; a < b; ++a)

std::vector<State> proposed_origami_solution(ProblemInstances problems)
{
  std::vector<State> results;
  for (auto problem : problems.instances)
  {
    Environment env = problem.start;

    vector<vector<int>> intermediate_one_grid;
    try
    {
      intermediate_one_grid = create_intermediate_state(env, problem.start.grid, problem.target.grid);
    }
    catch (...)
    {
      logging.fatal("Failed to create intermediate state, skipping this problem.");
      results.push_back(State{false, {}});
      continue;
    }
    vector<vector<int>> target = problem.target.grid;
    for (int col = 0; col < env.w; ++col)
    {
      int cnt = 0;
      for (int row = 0; row < env.h; ++row)
      {
        cnt += intermediate_one_grid[row][col];
        cnt -= target[row][col];
      }
      for (int row = 0; row < env.h; ++row)
      {
        if (cnt == 0)
          break;
        if (target[row][col] == 0)
        {
          target[row][col] = 1;
          cnt--;
        }
      }
    }
    State solution = row_rearrangement(env, Environment{env.h, env.w, intermediate_one_grid});
    {
      Environment current = Environment{env.h, env.w, intermediate_one_grid};

      int left_limit = env.h;
      int right_limit = 0;
      int top_limit = env.h;
      int bot_limit = 0;
      for (int row = 0; row < env.h; ++row)
      {
        for (int col = 0; col < env.w; ++col)
        {
          if (problem.target.grid[row][col] == 1)
          {
            left_limit = min(left_limit, col);
            right_limit = max(right_limit, col);
            top_limit = min(top_limit, row);
            bot_limit = max(bot_limit, row);
          }
        }
      }
      State result;

      // shrink to down
      for (int row = 1; row < current.h; ++row)
      {
        Move move;
        for (int j = row - 1; j >= 0; --j)
        {
          move.old_row.push_back(j);
          move.new_row.push_back(j + 1);
        }
        for (int col = left_limit; col <= right_limit; ++col)
        {
          if (current.grid[row][col] == 0)
          {
            move.old_col.push_back(col);
            move.new_col.push_back(col);
            for (int t = 0; t < row; ++t)
            {
              if (current.grid[t][col] == 1)
              {
                current.grid[t][col] = 0;
                current.grid[row][col] = 1;
                break;
              }
            }
          }
        }
        if (move.new_col.size() != 0)
        {
          result.placement.push_back(move);
        }
        int ok = 1;
        for (int c = left_limit; c <= right_limit; ++c)
        {
          int count = 0;
          for (int r = top_limit; r < current.h; ++r)
          {
            if (current.grid[r][c] == 1)
            {
              count++;
            }
          }
          if (count < bot_limit - top_limit + 1)
          {
            ok = 0;
            break;
          }
        }
        if (ok == 1)
        {
          break;
        }
      }
      for (int row = current.h - 2; row >= top_limit; row--)
      {
        Move move;
        for (int r = row + 1; r < current.h; ++r)
        {
          move.old_row.push_back(r);
          move.new_row.push_back(r - 1);
        }
        for (int col = left_limit; col <= right_limit; ++col)
        {
          if (current.grid[row][col] == 0)
          {
            move.old_col.push_back(col);
            move.new_col.push_back(col);
            for (int t = current.h - 1; t >= row; --t)
            {
              if (current.grid[t][col] == 1)
              {
                current.grid[row][col] = 1;
                current.grid[t][col] = 0;
                break;
              }
            }
          }
        }
        if (move.old_col.size() != 0)
        {
          result.placement.push_back(move);
        }
      }

      // merge with the previous solution
      solution.placement.insert(solution.placement.end(), result.placement.begin(), result.placement.end());
    }

    solution.isValidSolution = true;
    results.push_back(solution);
  }
  return results;
}
