#pragma once

#include "bits/stdc++.h"
#include "library/io/env.cpp"
#include "library/io/state.cpp"
#include "library/logger/logger.cpp"
#include "solution/proposed/alignment/alignment.cpp"
#include "solution/proposed/sorting/row_and_column_wise_reconfiguration.cpp"
#include "solution/proposed/problem_solving/gale_ryser.cpp"
#include "solution/proposed/problem_solving/util.cpp"
#include "solution/proposed/problem_solving/arbitrary_reconfiguration.cpp"

// Grid reconfiguration (optimized for square defect-free arrays)
State GridReconfiguration(vector<vector<int>> source_grid, bool use_peephole = true)
{
    const int h = source_grid.size();
    const int w = source_grid[0].size();

    // Calculate total number of atoms
    int total_atoms = 0;
    for (int r = 0; r < h; ++r)
    {
        for (int c = 0; c < w; ++c)
        {
            total_atoms += source_grid[r][c];
        }
    }

    // Calculate L (side length of target square)
    int L = (int)sqrt(total_atoms);

    // Check if we have enough atoms for L×L grid
    if (L * L > total_atoms)
    {
        throw std::invalid_argument("Not enough atoms to form a square grid of size LxL.");
    }

    // Verify grid reconfiguration condition (Section 4.3.3)
    int available_atoms = 0;
    for (int r = 0; r < h; ++r)
    {
        int row_sum = 0;
        for (int c = 0; c < w; ++c)
        {
            row_sum += source_grid[r][c];
        }
        available_atoms += min(row_sum, L);
    }

    if (available_atoms < L * L)
    {
        // Not enough atoms to form L×L grid, fallback to three-step
        vector<vector<int>> target_grid(h, vector<int>(w, 0));

        // Create L×L grid at top-left corner
        for (int r = 0; r < L && r < h; ++r)
        {
            for (int c = 0; c < L && c < w; ++c)
            {
                target_grid[r][c] = 1;
            }
        }
        int current_atoms = L * L;
        // Fill remaining positions with leftover atoms
        for (int r = 0; r < h; ++r)
        {
            for (int c = 0; c < w; ++c)
            {
                if (target_grid[r][c] == 0 && current_atoms < total_atoms)
                {
                    target_grid[r][c] = 1;
                    current_atoms++;
                }
            }
        }
        State three_step_result = ThreeStepArbitraryReconfiguration(source_grid, target_grid);
        three_step_result.is_three_step_strategy_enabled = true;
        return three_step_result;
    }

    // Phase 1: Row-wise compaction with staggered pattern
    // Create intermediate configuration using round-robin for L columns
    vector<vector<int>> intermediate_grid(h, vector<int>(w, 0));
    int target_col = 0;
    for (int r = 0; r < h; ++r)
    {
        // Count atoms in this row
        int row_atoms = 0;
        for (int c = 0; c < w; ++c)
        {
            row_atoms += source_grid[r][c];
        }

        // Limit to L atoms per row for the target area
        int atoms_to_use = min(row_atoms, L);

        // Distribute atoms in round-robin manner across L columns
        for (int i = 0; i < atoms_to_use; ++i)
        {
            intermediate_grid[r][target_col] = 1;
            target_col = (target_col + 1) % L; // Wrap around after L columns
        }

        // Place remaining atoms in rightmost positions (don't care region)
        int remaining_atoms = row_atoms - atoms_to_use;
        for (int c = L; c < w && remaining_atoms > 0; ++c)
        {
            intermediate_grid[r][c] = 1;
            remaining_atoms--;
        }
    }

    State solution_state;
    solution_state.grid = source_grid;
    solution_state.placement = vector<Move>();
    solution_state.is_three_step_strategy_enabled = false;
    // Apply partial row-wise reconfiguration (only L columns matter)
    PartialRowWiseReconfiguration(solution_state, intermediate_grid, L, use_peephole);

    // Phase 2: Up-align
    UpAlignment(solution_state, use_peephole);
    return solution_state;
}
