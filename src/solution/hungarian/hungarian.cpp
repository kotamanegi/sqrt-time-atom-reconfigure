#pragma once

#include "bits/stdc++.h"
#include "library/io/env.cpp"
#include "library/io/state.cpp"
#include "library/logger/logger.cpp"

using namespace std;
#define REP(a, b) for (int a = 0; a < b; ++a)

// Hungarian Algorithm implementation
class HungarianAlgorithm
{
private:
    int n; // size of the cost matrix
    vector<vector<int>> cost;
    vector<int> u, v;   // dual variables
    vector<int> p, way; // parent pointers and augmenting path

public:
    HungarianAlgorithm(const vector<vector<int>> &cost_matrix) : cost(cost_matrix)
    {
        n = cost.size();
        u.assign(n + 1, 0);
        v.assign(n + 1, 0);
        p.assign(n + 1, 0);
        way.assign(n + 1, 0);
    }

    vector<int> solve()
    {
        for (int i = 1; i <= n; ++i)
        {
            p[0] = i;
            int j0 = 0;
            vector<int> minv(n + 1, INT_MAX);
            vector<bool> used(n + 1, false);

            do
            {
                used[j0] = true;
                int i0 = p[j0];
                int delta = INT_MAX;
                int j1;

                for (int j = 1; j <= n; ++j)
                {
                    if (!used[j])
                    {
                        int cur = cost[i0 - 1][j - 1] - u[i0] - v[j];
                        if (cur < minv[j])
                        {
                            minv[j] = cur;
                            way[j] = j0;
                        }
                        if (minv[j] < delta)
                        {
                            delta = minv[j];
                            j1 = j;
                        }
                    }
                }

                for (int j = 0; j <= n; ++j)
                {
                    if (used[j])
                    {
                        u[p[j]] += delta;
                        v[j] -= delta;
                    }
                    else
                    {
                        minv[j] -= delta;
                    }
                }

                j0 = j1;
            } while (p[j0] != 0);

            do
            {
                int j1 = way[j0];
                p[j0] = p[j1];
                j0 = j1;
            } while (j0);
        }

        vector<int> assignment(n);
        for (int j = 1; j <= n; ++j)
        {
            if (p[j] != 0)
            {
                assignment[p[j] - 1] = j - 1;
            }
        }
        return assignment;
    }
};

State hungarian_solution(ProblemInstance problem)
{
    // Get target configuration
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

    // Extract source and target positions
    vector<pair<int, int>> source_positions;
    vector<pair<int, int>> target_positions;

    int h = problem.start.h;
    int w = problem.start.w;

    for (int row = 0; row < h; ++row)
    {
        for (int col = 0; col < w; ++col)
        {
            if (problem.start.grid[row][col] == 1)
            {
                source_positions.push_back({row, col});
            }
            if (target_configuration[row][col] == 1)
            {
                target_positions.push_back({row, col});
            }
        }
    }

    logging.info("Starting Hungarian");

    int num_source = source_positions.size();
    int num_target = target_positions.size();

    // Handle case where target has fewer atoms than source
    if (num_target < num_source)
    {
        // Add dummy target positions with high cost to balance the matrix
        int dummy_count = num_source - num_target;
        for (int i = 0; i < dummy_count; ++i)
        {
            // Use an invalid position as dummy
            target_positions.push_back({-1, -1});
        }
    }

    int num_atoms = source_positions.size();

    // Build cost matrix using Manhattan distance
    vector<vector<int>> cost_matrix(num_atoms, vector<int>(num_atoms));
    for (int i = 0; i < num_atoms; ++i)
    {
        for (int j = 0; j < num_atoms; ++j)
        {
            if (target_positions[j].first == -1)
            {
                // Dummy target: assign very high cost
                cost_matrix[i][j] = 2 * (h + w); // Avoid overflow
            }
            else
            {
                int manhattan_distance = abs(source_positions[i].first - target_positions[j].first) +
                                         abs(source_positions[i].second - target_positions[j].second);
                cost_matrix[i][j] = manhattan_distance;
            }
        }
    }

    // Solve using Hungarian algorithm
    HungarianAlgorithm hungarian(cost_matrix);
    vector<int> assignment = hungarian.solve();

    // Generate moves (one atom per move)
    State result;
    result.grid = problem.start.grid;

    logging.info("Starting move generation");

    // loop so that topological order is always preserved.
    REP(loops, num_atoms)
    {
        for (int i = 0; i < num_atoms; ++i)
        {
            int target_idx = assignment[i];
            // Skip atoms assigned to dummy targets
            if (target_positions[target_idx].first == -1)
            {
                continue;
            }
            if (source_positions[i] != target_positions[target_idx])
            {
                int x1 = source_positions[i].first, y1 = source_positions[i].second;
                int x2 = target_positions[target_idx].first, y2 = target_positions[target_idx].second;
                if (result.grid[x1][y1] == 0 || result.grid[x2][y2] == 1)
                {
                    continue;
                }
                Move move;
                move.old_row.push_back(source_positions[i].first);
                move.old_col.push_back(source_positions[i].second);
                move.new_row.push_back(target_positions[target_idx].first);
                move.new_col.push_back(target_positions[target_idx].second);
                result.placement.push_back(move);
                result.grid[x1][y1] = 0;
                result.grid[x2][y2] = 1;
            }
        }
    }

    return result;
}