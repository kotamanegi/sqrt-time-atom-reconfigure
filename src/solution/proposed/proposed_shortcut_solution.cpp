
#pragma once

#include "bits/stdc++.h"
#include "library/io/env.cpp"
#include "library/io/state.cpp"
#include "library/logger/logger.cpp"
#include "solution/proposed/proposed_core.cpp"

using namespace std;
#define REP(a, b) for (int a = 0; a < b; ++a)

std::vector<State> proposed_shortcut_solution(ProblemInstances problems)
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
    State move_gather = row_rearrangement(env, Environment{env.h, env.w, intermediate_one_grid});
    State move_gather2 = col_arrangement(Environment{env.h, env.w, intermediate_one_grid}, Environment{env.h, env.w, target});
    State solution = move_gather;
    solution.placement.insert(solution.placement.end(), move_gather2.placement.begin(), move_gather2.placement.end());
    solution.isValidSolution = true;
    results.push_back(solution);
  }
  return results;
}
