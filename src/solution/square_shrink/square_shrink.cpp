// Based on: https://arxiv.org/pdf/2411.05061

#pragma once

#include "bits/stdc++.h"
#include "library/io/env.cpp"
#include "library/io/state.cpp"
#include "library/logger/logger.cpp"

using namespace std;
#define REP(a, b) for (int a = 0; a < b; ++a)

pair<State, Environment> row_rearrange(Environment start, Environment target)
{
    // starting row rearrangement
    vector<Move> moves;

    vector<int> target_col;
    for (int i = 0; i < start.h; ++i)
    {
        for (int j = 0; j < start.w; ++j)
        {
            if (target.grid[i][j] == 1)
            {
                target_col.push_back(j);
            }
        }
    }
    vector<vector<int>> result(start.h, vector<int>(start.w, 0));

    // each rows.
    for (int row = 0; row < start.h; ++row)
    {
        set<int> go_pos;
        int cnt = 0;
        vector<int> current_pos;
        for (int col = 0; col < start.w; ++col)
        {
            if (start.grid[row][col] == 1)
            {
                current_pos.push_back(col);
                cnt++;
            }
        }
        while (cnt != 0)
        {
            if (target_col.size() == 0 || go_pos.count(target_col.back()) == 1)
            {
                // bad news -- we need to find another point (just to evacuate)
                for (int j = 0; j < start.w; ++j)
                {
                    if (start.w / 2 - j >= 0 && go_pos.count(start.w / 2 - j) == 0)
                    {
                        go_pos.insert(start.w / 2 - j);
                        break;
                    }
                    if (start.w / 2 + j < start.w && go_pos.count(start.w / 2 + j) == 0)
                    {
                        go_pos.insert(start.w / 2 + j);
                        break;
                    }
                }
            }
            else
            {
                go_pos.insert(target_col.back());
                target_col.pop_back();
            }
            cnt--;
        }
        // greedy move it.
        vector<int> target_pos = vector<int>(go_pos.begin(), go_pos.end());
        while (target_pos != current_pos)
        {
            Move move;
            move.old_row.push_back(row);
            move.new_row.push_back(row);
            for (int i = 0; i < current_pos.size(); ++i)
            {
                if (current_pos[i] < target_pos[i])
                {
                    move.old_col.push_back(current_pos[i]);
                    move.new_col.push_back(current_pos[i] + 1);
                    current_pos[i]++;
                }
                else if (current_pos[i] > target_pos[i])
                {
                    move.old_col.push_back(current_pos[i]);
                    move.new_col.push_back(current_pos[i] - 1);
                    current_pos[i]--;
                }
            }
            moves.push_back(move);
        }
        for (int i = 0; i < current_pos.size(); ++i)
        {
            result[row][current_pos[i]] = 1;
        }
    }

    return {State{false, moves}, Environment{start.h, start.w, result}};
}

pair<State, Environment> col_rearrange(Environment start, Environment target)
{
    // starting row rearrangement
    vector<Move> moves;

    vector<vector<int>> result(start.h, vector<int>(start.w, 0));

    // each cols
    for (int col = 0; col < start.w; ++col)
    {
        set<int> go_pos;
        int cnt = 0;
        vector<int> current_pos;
        for (int row = 0; row < start.h; ++row)
        {
            if (start.grid[row][col] == 1)
            {
                current_pos.push_back(row);
                cnt++;
            }
            if (target.grid[row][col] == 1)
            {
                go_pos.insert(row);
                cnt--;
            }
        }
        if (cnt < 0)
        {
            logging.error("Failure to do col rearrangement");
            throw runtime_error("Failure to do col rearrangement");
        }
        while (cnt != 0)
        {
            // bad news -- we need to find another point (just to evacuate)
            for (int j = 0; j < start.h; ++j)
            {
                if (start.h / 2 - j >= 0 && go_pos.count(start.h / 2 - j) == 0)
                {
                    go_pos.insert(start.h / 2 - j);
                    break;
                }
                if (start.h / 2 + j < start.h && go_pos.count(start.h / 2 + j) == 0)
                {
                    go_pos.insert(start.h / 2 + j);
                    break;
                }
            }
            cnt--;
        }

        // greedy move it.
        vector<int> target_pos = vector<int>(go_pos.begin(), go_pos.end());
        while (target_pos != current_pos)
        {
            Move move;
            move.old_col.push_back(col);
            move.new_col.push_back(col);
            for (int i = 0; i < current_pos.size(); ++i)
            {
                if (current_pos[i] < target_pos[i])
                {
                    move.old_row.push_back(current_pos[i]);
                    move.new_row.push_back(current_pos[i] + 1);
                    current_pos[i]++;
                }
                else if (current_pos[i] > target_pos[i])
                {
                    move.old_row.push_back(current_pos[i]);
                    move.new_row.push_back(current_pos[i] - 1);
                    current_pos[i]--;
                }
            }
            moves.push_back(move);
        }
        for (int i = 0; i < current_pos.size(); ++i)
        {
            result[current_pos[i]][col] = 1;
        }
    }
    return {State{false, moves}, Environment{start.h, start.w, result}};
}

std::vector<State> square_shrink_solution(ProblemInstances problems)
{
    std::vector<State> results;
    for (auto problem : problems.instances)
    {
        Environment env = problem.start;
        try
        {
            pair<State, Environment> row_arranged = row_rearrange(problem.start, problem.target);
            pair<State, Environment> final_arranged = col_rearrange(row_arranged.second, problem.target);
            State solution = row_arranged.first;
            solution.placement.insert(solution.placement.end(), final_arranged.first.placement.begin(), final_arranged.first.placement.end());
            solution.isValidSolution = true;
            results.push_back(solution);
        }
        catch (std::exception &e)
        {
            logging.error("Failed to create intermediate state");
            logging.info(e.what());
            results.push_back(State{false, {}});
        }
    }
    return results;
}