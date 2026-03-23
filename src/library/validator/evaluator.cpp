#pragma once

#include "library/validator/simulator.cpp"
#include "library/io/env.cpp"
#include "library/io/state.cpp"
#include "library/io/analysis.cpp"
#include "library/logger/logger.cpp"

SolutionEvaluationResult evaluate(State s, Environment env)
{
    logger &log = logger::get_instance();
    if (s.placement.empty())
    {
        log.error("No placement found in the state. Marked as unsuccessful.");
        return {false, false, 0, 0, 0.0};
    }

    SolutionEvaluationResult result;
    result.number_of_captures = 0;
    result.movement_distance_linear = 0;
    result.movement_distance_squared = 0.0;
    result.avg_moved_atoms = 0.0;
    result.avg_moved_distance = 0.0;
    result.avg_moved_count_per_atom = 0.0;
    result.is_three_step_strategy_enabled = s.is_three_step_strategy_enabled;
    result.is_successful = true;

    vector<vector<int>> grid = env.grid;

    // Process each move in the placement sequence
    for (const Move &move : s.placement)
    {
        // Count this as one capture operation (parallel capture of multiple atoms)
        result.number_of_captures++;

        double max_squared_distance = 0.0;
        int max_linear_distance = 0;

        for (int i = 0; i < move.old_row.size(); ++i)
        {
            for (int j = 0; j < move.old_col.size(); ++j)
            {
                // Calculate the squared distance for this atom movement
                int old_r = move.old_row[i];
                int old_c = move.old_col[j];
                int new_r = move.new_row[i];
                int new_c = move.new_col[j];

                // Calculate Manhattan distance (L1 norm) - linear distance
                int linear_distance = abs(new_r - old_r) + abs(new_c - old_c);

                // Calculate Euclidean distance squared (L2 norm squared) - squared distance
                double squared_distance = sqrt((new_r - old_r) * (new_r - old_r) + (new_c - old_c) * (new_c - old_c));

                // Update max distances
                max_squared_distance = max(max_squared_distance, squared_distance);
                max_linear_distance = max(max_linear_distance, linear_distance);
            }
        }

        result.movement_distance_linear += max_linear_distance;
        result.movement_distance_squared += sqrt(max_squared_distance);

        // reflect moves.
        int h = grid.size();
        int w = grid[0].size();

        vector<vector<int>> new_grid(h, vector<int>(w, 0));
        for (int i = 0; i < move.old_row.size(); ++i)
        {
            for (int j = 0; j < move.old_col.size(); ++j)
            {
                if (grid[move.old_row[i]][move.old_col[j]] == 1)
                {
                    result.avg_moved_count_per_atom += 1.0;
                    result.avg_moved_atoms += 1.0;
                    result.avg_moved_distance += sqrt((move.new_row[i] - move.old_row[i]) * (move.new_row[i] - move.old_row[i]) + (move.new_col[j] - move.old_col[j]) * (move.new_col[j] - move.old_col[j]));
                }
                new_grid[move.new_row[i]][move.new_col[j]] += grid[move.old_row[i]][move.old_col[j]];
                grid[move.old_row[i]][move.old_col[j]] = 0;
            }
        }
        for (int i = 0; i < grid.size(); ++i)
        {
            for (int j = 0; j < grid[0].size(); ++j)
            {
                grid[i][j] += new_grid[i][j];
            }
        }
    }
    int number_of_atoms = 0;
    for (const auto &row : s.grid)
    {
        for (const auto &cell : row)
        {
            if (cell == 1)
                number_of_atoms++;
        }
    }
    result.avg_moved_count_per_atom /= number_of_atoms;
    result.avg_moved_atoms /= result.number_of_captures;
    result.avg_moved_distance /= number_of_atoms;
    return result;
}