#pragma once

#include "bits/stdc++.h"
#include "library/io/env.cpp"
#include "library/io/state.cpp"
#include "library/logger/logger.cpp"

using namespace std;
#define REP(a, b) for (int a = 0; a < b; ++a)

State row_by_row_rearrange(Environment start, Environment target)
{
    logger &logging = logger::get_instance();
    if (start.h != target.h || start.w != target.w)
    {
        logging.error("Start and target environment size mismatch in row_by_row_rearrange");
        throw runtime_error("Start and target environment size mismatch in row_by_row_rearrange");
    }
    assert(start.h == start.grid.size() && start.w == start.grid[0].size());
    vector<Move> moves;
    for (int row = 0; row < start.h; ++row)
    {
        Move move;
        move.old_row.push_back(row);
        move.new_row.push_back(row);
        vector<int> current_pos;
        vector<int> target_pos;
        for (int col = 0; col < start.w; ++col)
        {
            if (start.grid[row][col] == 1)
            {
                current_pos.push_back(col);
            }
            if (target.grid[row][col] == 1)
            {
                target_pos.push_back(col);
            }
        }
        move.old_col = current_pos;
        move.new_col = target_pos;
        if (current_pos.size() != target_pos.size())
        {
            throw runtime_error("Current and target positions size mismatch in row_by_row_rearrange");
        }
        moves.push_back(move);
    }
    return State{moves};
}
State column_by_column_rearrange(Environment start, Environment target)
{
    vector<Move> moves;
    for (int col = 0; col < start.w; ++col)
    {
        Move move;
        move.old_col.push_back(col);
        move.new_col.push_back(col);
        vector<int> current_pos;
        vector<int> target_pos;
        for (int row = 0; row < start.h; ++row)
        {
            if (start.grid[row][col] == 1)
            {
                current_pos.push_back(row);
            }
            if (target.grid[row][col] == 1)
            {
                target_pos.push_back(row);
            }
        }
        move.old_row = current_pos;
        move.new_row = target_pos;
        moves.push_back(move);
    }
    return State{moves};
}

Environment tetrimino_construction(Environment start, int Left, int Right)
{
    vector<int> spinning_candidates;
    for (int i = Left; i <= Right; ++i)
    {
        spinning_candidates.push_back(i);
    }
    vector<int> remaining_candidates;
    for (int i = 1; i < start.w; ++i)
    {
        int A = start.w / 2 - i;
        int B = start.w / 2 + i;
        if (A < Left && A >= 0)
        {
            remaining_candidates.push_back(A);
        }
        if (B > Right && B < start.w)
        {
            remaining_candidates.push_back(B);
        }
    }

    Environment target;
    target.h = start.h;
    target.w = start.w;
    target.grid = vector<vector<int>>(start.h, vector<int>(start.w, 0));

    int spinning_index = 0;

    for (int row = 0; row < start.h; ++row)
    {
        vector<int> current_pos;
        for (int col = 0; col < start.w; ++col)
        {
            if (start.grid[row][col] == 1)
            {
                current_pos.push_back(col);
            }
        }
        // greedy move it.
        vector<int> target_pos;
        int spin_counter = min(current_pos.size(), spinning_candidates.size());
        int remaining_counter = current_pos.size() - spin_counter;
        for (int i = 0; i < spin_counter; ++i)
        {
            target_pos.push_back(spinning_candidates[spinning_index]);
            spinning_index = (spinning_index + 1) % spinning_candidates.size();
        }
        for (int i = 0; i < remaining_counter; ++i)
        {
            target_pos.push_back(remaining_candidates[i]);
        }
        sort(target_pos.begin(), target_pos.end());
        for (int i = 0; i < target_pos.size(); ++i)
        {
            target.grid[row][target_pos[i]] = 1;
        }
    }
    return target;
}

Environment tetrimino_elimination(Environment start, int Top, int Bottom)
{
    // starting col rearrangement
    Environment target;
    target.h = start.h;
    target.w = start.w;
    target.grid = vector<vector<int>>(start.h, vector<int>(start.w, 0));

    vector<int> spinning_candidates;
    for (int i = Top; i <= Bottom; ++i)
    {
        spinning_candidates.push_back(i);
    }
    vector<int> remaining_candidates;
    for (int i = 1; i < start.h; ++i)
    {
        int A = start.h / 2 - i;
        int B = start.h / 2 + i;
        if (A < Top && A >= 0)
        {
            remaining_candidates.push_back(A);
        }
        if (B > Bottom && B < start.h)
        {
            remaining_candidates.push_back(B);
        }
    }
    for (int col = 0; col < start.h; ++col)
    {
        if (col < Top || col > Bottom)
        {
            for (int row = 0; row < start.w; ++row)
            {
                target.grid[row][col] = start.grid[row][col];
            }
        }
    }

    int spinning_index = 0;

    for (int col = Top; col <= Bottom; ++col)
    {
        vector<int> current_pos;
        for (int row = 0; row < start.h; ++row)
        {
            if (start.grid[row][col] == 1)
            {
                current_pos.push_back(row);
            }
        }

        // greedy move it.
        vector<int> target_pos;
        int spin_counter = min(current_pos.size(), spinning_candidates.size());
        if (spin_counter != spinning_candidates.size())
        {
            // You cannot fill the grid.
            throw runtime_error("Not enough spinning candidates for column rearrangement");
        }
        int remaining_counter = current_pos.size() - spin_counter;
        for (int i = 0; i < spin_counter; ++i)
        {
            target_pos.push_back(spinning_candidates[spinning_index]);
            spinning_index = (spinning_index + 1) % spinning_candidates.size();
        }
        for (int i = 0; i < remaining_counter; ++i)
        {
            target_pos.push_back(remaining_candidates[i]);
        }
        sort(target_pos.begin(), target_pos.end());

        for (int i = 0; i < target_pos.size(); ++i)
        {
            target.grid[target_pos[i]][col] = 1;
        }
    }
    return target;
}

State tetris_solution(ProblemInstance problem)
{
    // Tetris solution for GRID_RECONFIGURATION problem
    // Not applicable for ARBITRARY_RECONFIGURATION
    assert(problem.problem_type == ProblemType::GRID_RECONFIGURATION);
    int number_of_atoms = 0;
    for (auto row : problem.start.grid)
    {
        for (auto atom : row)
        {
            number_of_atoms += atom;
        }
    }
    const int n = problem.start.h;
    const int L = sqrt(number_of_atoms);
    // -0 -- n-1 の間に サイズ L x L のグリッドを作成する
    const int Left = (n - L) / 2;
    const int Right = Left + L - 1;

    State result = State{{}};
    Environment env = problem.start;
    try
    {
        Environment tetrimino_formed = tetrimino_construction(env, Left, Right);
        Environment tetrimino_removed = tetrimino_elimination(tetrimino_formed, Left, Right);
        auto row_arranged = row_by_row_rearrange(env, tetrimino_formed);
        auto final_arranged = column_by_column_rearrange(tetrimino_formed, tetrimino_removed);
        State solution = row_arranged;
        solution.placement.insert(solution.placement.end(), final_arranged.placement.begin(), final_arranged.placement.end());
        solution.grid = tetrimino_removed.grid;
        result = solution;
    }
    catch (std::exception &e)
    {
        logging.error("Failed to create intermediate state");
        logging.info(e.what());
        result = State{{}};
    }
    return result;
}