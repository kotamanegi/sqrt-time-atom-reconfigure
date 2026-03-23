#pragma once

#include "bits/stdc++.h"
#include "library/io/env.cpp"
#include "library/io/state.cpp"
#include "library/logger/logger.cpp"
#include "solution/proposed/problem_solving/gale_ryser.cpp"
#include "solution/tetris/original_tetris_rearrange.cpp"

using namespace std;
#define REP(a, b) for (int a = 0; a < b; ++a)

State arbitrary_tetris_solution(ProblemInstance problem)
{
    // Tetris solution for arbitrary problem
    assert(problem.problem_type == ARBITRARY_RECONFIGURATION || problem.problem_type == L_RECONFIGURATION);

    State result = State{{}};
    const int h = problem.start.h;
    const int w = problem.start.w;
    Environment start = problem.start;
    Environment target = problem.target_for_arbitrary_reconfiguration;

    logger &logging = logger::get_instance();

    try
    {
        // Check Gale-Ryser condition between start and target
        vector<int> start_row_sums(start.h, 0);
        vector<int> start_col_sums(start.w, 0);
        vector<int> target_col_sums(target.w, 0);
        vector<int> target_row_sums(target.h, 0);
        for (int r = 0; r < target.h; ++r)
        {
            for (int c = 0; c < target.w; ++c)
            {
                target_row_sums[r] += target.grid[r][c];
                target_col_sums[c] += target.grid[r][c];
                start_row_sums[r] += start.grid[r][c];
                start_col_sums[c] += start.grid[r][c];
            }
        }
        GaleRyser gr = GaleRyser();
        vector<pair<Environment, int>> intermediate_states; // (state, row-wise or column-wise)
        if (gr.CanConstruct(start_row_sums, target_col_sums))
        {
            // 2 steps.
            intermediate_states.push_back({Environment{h, w, gr.ConstructMatrix(start_row_sums, target_col_sums)}, 0});
            intermediate_states.push_back({target, 1});
        }
        else
        {
            throw runtime_error("Gale-Ryser condition not satisfied between start and target");
        }

        result.grid = start.grid;
        for (auto x : intermediate_states)
        {
            State new_state;
            if (x.second == 0)
            {
                new_state = row_by_row_rearrange(Environment{h, w, result.grid}, x.first);
            }
            else
            {
                new_state = column_by_column_rearrange(Environment{h, w, result.grid}, x.first);
            }
            result.grid = x.first.grid;
            result.placement.insert(result.placement.end(), new_state.placement.begin(), new_state.placement.end());
        }
        return result;
    }
    catch (...)
    {
        logging.error("Failed to create intermediate state");
        result = State{{}};
        return result;
    }
    return result;
}