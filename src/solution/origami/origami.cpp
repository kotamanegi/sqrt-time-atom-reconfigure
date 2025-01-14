#pragma once

#include "bits/stdc++.h"
#include "library/io/env.cpp"
#include "library/io/state.cpp"
#include "library/logger/logger.cpp"
#include "library/validator/simulator.cpp"

using namespace std;
#define REP(a, b) for (int a = 0; a < b; ++a)

std::vector<State> origami_solution(ProblemInstances problems)
{
  std::vector<State> results;
  for (auto problem : problems.instances)
  {
    try
    {
      Environment env = problem.start;
      // initialize with empty
      State result = State{true, {}};
      // first we move it to the left.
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

      for (int col = env.w - 2; col >= 0; --col)
      {
        Move move;
        for (int j = col + 1; j < env.w; ++j)
        {
          move.old_col.push_back(j);
          move.new_col.push_back(j - 1);
        }
        for (int row = 0; row < env.h; ++row)
        {
          if (env.grid[row][col] == 0)
          {
            move.old_row.push_back(row);
            move.new_row.push_back(row);
            for (int t = env.w - 1; t >= col; --t)
            {
              if (env.grid[row][t] == 1)
              {
                env.grid[row][t] = 0;
                env.grid[row][col] = 1;
                break;
              }
            }
          }
        }
        if (move.new_row.size() != 0)
        {
          result.placement.push_back(move);
        }

        // check if rightmost is the right_limit
        int ok = 1;
        for (int row = 0; row < env.h; ++row)
        {
          for (int col = right_limit + 1; col < env.w; ++col)
          {
            if (env.grid[row][col] == 1)
            {
              ok = 0;
              break;
            }
          }
          if (ok == 0)
          {
            break;
          }
        }
        if (ok == 1)
        {
          // everything goes to the rightmost place.
          break;
        }
      }

      for (int col = 1; col <= right_limit; ++col)
      {
        // do loop.
        Move move;
        for (int j = col - 1; j >= 0; --j)
        {
          move.old_col.push_back(j);
          move.new_col.push_back(j + 1);
        }
        for (int row = 0; row < env.h; ++row)
        {
          if (env.grid[row][col] == 0)
          {
            move.old_row.push_back(row);
            move.new_row.push_back(row);
            for (int t = 0; t < col; ++t)
            {
              if (env.grid[row][t] == 1)
              {
                env.grid[row][t] = 0;
                env.grid[row][col] = 1;
                break;
              }
            }
          }
        }
        if (move.new_row.size() != 0)
        {
          result.placement.push_back(move);
        }
      }

      vector<vector<int>> intermediate_one_grid(env.h, vector<int>(env.w, 0));
      int index = 0;
      for (int row = 0; row < env.h; ++row)
      {
        int on_skip = 0;
        for (int col = 0; col < env.w; ++col)
        {
          if (env.grid[row][col] == 1 && on_skip < right_limit - left_limit + 1)
          {
            on_skip++;
            intermediate_one_grid[row][(index % (right_limit - left_limit + 1)) + left_limit] = 1;
            index++;
          }
        }
      }
      // gather to left.
      for (int col = right_limit; col > left_limit; --col)
      {
        Move move;
        for (int j = 1; j <= col; ++j)
        {
          move.old_col.push_back(j);
          move.new_col.push_back(j - 1);
        }
        for (int row = 0; row < env.h; ++row)
        {
          if (intermediate_one_grid[row][col] == 0 && env.grid[row][col] == 1)
          {
            move.old_row.push_back(row);
            move.new_row.push_back(row);
            for (int t = col - 1; t >= 0; --t)
            {
              if (env.grid[row][t] == 0)
              {
                env.grid[row][col] = 0;
                env.grid[row][t] = 1;
                break;
              }
            }
          }
        }
        if (move.new_row.size() != 0)
        {
          result.placement.push_back(move);
        }
      }

      // shrink to down
      for (int row = 1; row < env.h; ++row)
      {
        Move move;
        for (int j = row - 1; j >= 0; --j)
        {
          move.old_row.push_back(j);
          move.new_row.push_back(j + 1);
        }
        for (int col = left_limit; col <= right_limit; ++col)
        {
          if (env.grid[row][col] == 0)
          {
            move.old_col.push_back(col);
            move.new_col.push_back(col);
            for (int t = 0; t < row; ++t)
            {
              if (env.grid[t][col] == 1)
              {
                env.grid[t][col] = 0;
                env.grid[row][col] = 1;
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
          for (int r = top_limit; r < env.h; ++r)
          {
            if (env.grid[r][c] == 1)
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
      for (int row = env.h - 2; row >= top_limit; row--)
      {
        Move move;
        for (int r = row + 1; r < env.h; ++r)
        {
          move.old_row.push_back(r);
          move.new_row.push_back(r - 1);
        }
        for (int col = left_limit; col <= right_limit; ++col)
        {
          if (env.grid[row][col] == 0)
          {
            move.old_col.push_back(col);
            move.new_col.push_back(col);
            for (int t = env.h - 1; t >= row; --t)
            {
              if (env.grid[t][col] == 1)
              {
                env.grid[row][col] = 1;
                env.grid[t][col] = 0;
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

      for (int i = 0; i < env.h; ++i)
      {
        for (int j = 0; j < env.w; ++j)
        {
          if (env.grid[i][j] == 0 && problem.target.grid[i][j] == 1)
          {
            result.isValidSolution = false;
            break;
          }
        }
      }
      results.push_back(result);
    }
    catch (...)
    {
      logging.fatal("Failed to create intermediate state, skipping this problem.");
      results.push_back(State{false, {}});
    }
  }
  return results;
}