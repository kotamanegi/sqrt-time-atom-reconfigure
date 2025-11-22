#pragma once

#include "bits/stdc++.h"
#include "library/io/env.cpp"
#include "library/io/state.cpp"
#include "library/logger/logger.cpp"

using namespace std;
#define REP(a, b) for (int a = 0; a < b; ++a)

State hungarian_solution(ProblemInstance problem)
{
    // always success.
    vector<vector<int>> target_configuration;
    if (problem.problem_type == ProblemType::ARBITRARY_RECONFIGURATION)
    {
        target_configuration = problem.target_for_arbitrary_reconfiguration.grid;
    }
    else
    {
        // GRID_RECONFIGURATION
        int h = problem.start.h;
        int w = problem.start.w;
        target_configuration = vector<vector<int>>(h, vector<int>(w, 0));
        int fill_count = 0;
        for (int row = 0; row < h; ++row)
        {
            for (int col = 0; col < w; ++col)
            {
                if (problem.start.grid[row][col] == 1)
                {
                    fill_count++;
                }
            }
        }
        int small_grid = sqrt(fill_count);
        int l = h / 2 - small_grid / 2;
        int r = l + small_grid;
        for (int row = l; row < r; ++row)
        {
            for (int col = l; col < r; ++col)
            {
                target_configuration[row][col] = 1;
            }
        }
    }

    State result;
    REP(i, n)
    {
    }

    return result;
}