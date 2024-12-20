#pragma once

#include "bits/stdc++.h"
#include "library/io/env.cpp"
#include "library/io/state.cpp"
#include "library/logger/logger.cpp"
#include "solution/proposed/proposed_core.cpp"

using namespace std;
#define REP(a, b) for (int a = 0; a < b; ++a)

std::vector<State> proposed_full_solution(ProblemInstances problems)
{
  std::vector<State> results;
  for (auto problem : problems.instances)
  {
    Environment env = problem.start;
    vector<vector<int>> narashi(env.h, vector<int>(env.w, 0));
    int itr = 0;
    for (int col = 0; col < env.w; ++col)
    {
      for (int row = 0; row < env.h; ++row)
      {
        if (problem.start.grid[row][col] == 1)
        {
          narashi[itr % env.h][col] = 1;
          itr++;
        }
      }
    }
    vector<vector<int>> intermediate_one_grid;
    intermediate_one_grid = create_intermediate_state(env, narashi, problem.target.grid);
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
    State narashi_move = col_arrangement(env, Environment{env.h, env.w, narashi});
    State move_gather = row_rearrangement(Environment{env.h, env.w, narashi}, Environment{env.h, env.w, intermediate_one_grid});
    State move_gather2 = col_arrangement(Environment{env.h, env.w, intermediate_one_grid}, Environment{env.h, env.w, target});
    State solution = narashi_move;
    solution.placement.insert(solution.placement.end(), move_gather.placement.begin(), move_gather.placement.end());
    solution.placement.insert(solution.placement.end(), move_gather2.placement.begin(), move_gather2.placement.end());
    solution.isValidSolution = true;
    results.push_back(solution);
  }
  return results;
}
