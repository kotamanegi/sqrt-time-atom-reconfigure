#pragma once

#include "bits/stdc++.h"
#include "library/io/env.cpp"
#include "library/io/state.cpp"
#include "library/logger/logger.cpp"
#include "solution/proposed/sorting/row_and_column_wise_reconfiguration.cpp"
#include "solution/proposed/problem_solving/gale_ryser.cpp"
#include "solution/proposed/problem_solving/util.cpp"

// Three-step arbitrary reconfiguration (guaranteed success)
State ThreeStepArbitraryReconfiguration(vector<vector<int>> source_grid, vector<vector<int>> target_grid)
{
    logger &log = logger::get_instance();

    const int h = source_grid.size();
    const int w = source_grid[0].size();

    State solution_state;
    solution_state.grid = source_grid;
    solution_state.placement = vector<Move>();

    // Verify atom count consistency
    int source_total = 0, target_total = 0;
    for (int r = 0; r < h; ++r)
    {
        for (int c = 0; c < w; ++c)
        {
            source_total += source_grid[r][c];
            target_total += target_grid[r][c];
        }
    }

    if (source_total != target_total)
    {
        log.error("Source and target configurations must have the same number of atoms.");
        throw std::invalid_argument("Source and target configurations must have the same number of atoms.");
    }

    // Phase 1: Equalizing Phase - A^(src) → A^(equalized)
    vector<vector<int>> equalized_grid = CreateEqualizedConfiguration(source_grid);

    // Verify equalized property
    if (!VerifyEqualizedProperty(equalized_grid))
    {
        log.error("Equalized property verification failed.");
        throw std::invalid_argument("Equalized property verification failed.");
    }

    // Phase 2: Row-Matching Phase - A^(equalized) → A^(int.)
    vector<int> equalized_row_sums = GetRowSums(equalized_grid);
    vector<int> target_column_sums = GetColumnSums(target_grid);

    // Create intermediate configuration using Gale-Ryser theorem
    vector<vector<int>> intermediate_grid = GaleRyser::ConstructMatrix(equalized_row_sums, target_column_sums);

    if (intermediate_grid.empty())
    {
        log.error("Gale-Ryser construction failed.");
        throw std::invalid_argument("Gale-Ryser construction failed.");
    }

    ColumnWiseReconfiguration(solution_state, equalized_grid);

    RowWiseReconfiguration(solution_state, intermediate_grid);

    // Phase 3: Final-Matching Phase - A^(int.) → A^(target)
    ColumnWiseReconfiguration(solution_state, target_grid);
    return solution_state;
}

// Two-step arbitrary reconfiguration (optimized, may fail)
State TwoStepArbitraryReconfiguration(vector<vector<int>> source_grid, vector<vector<int>> target_grid)
{
    const int h = source_grid.size();
    const int w = source_grid[0].size();

    State solution_state;
    solution_state.grid = source_grid;
    solution_state.placement = vector<Move>();

    // Verify atom count consistency
    int source_total = 0, target_total = 0;
    for (int r = 0; r < h; ++r)
    {
        for (int c = 0; c < w; ++c)
        {
            source_total += source_grid[r][c];
            target_total += target_grid[r][c];
        }
    }

    if (source_total != target_total)
    {
        logger &log = logger::get_instance();
        log.error("Source and target configurations must have the same number of atoms.");
        throw std::invalid_argument("Source and target configurations must have the same number of atoms.");
    }

    vector<int> source_row_sums = GetRowSums(source_grid);
    vector<int> source_column_sums = GetColumnSums(source_grid);
    vector<int> target_row_sums = GetRowSums(target_grid);
    vector<int> target_column_sums = GetColumnSums(target_grid);

    // Try Path 1: Row-wise then Column-wise
    bool path1_possible = GaleRyser::CanConstruct(source_row_sums, target_column_sums);
    if (path1_possible)
    {
        // Create intermediate configuration for Path 1
        vector<vector<int>> intermediate_grid = GaleRyser::ConstructMatrix(source_row_sums, target_column_sums);

        if (!intermediate_grid.empty())
        {
            // Step 1: Row-wise reconfiguration
            RowWiseReconfiguration(solution_state, intermediate_grid);
            // Step 2: Column-wise reconfiguration
            ColumnWiseReconfiguration(solution_state, target_grid);
            return solution_state;
        }
    }

    // Try Path 2: Column-wise then Row-wise
    bool path2_possible = GaleRyser::CanConstruct(target_row_sums, source_column_sums);
    if (path2_possible)
    {
        // Create intermediate configuration for Path 2
        vector<vector<int>> intermediate_grid = GaleRyser::ConstructMatrix(target_row_sums, source_column_sums);
        if (!intermediate_grid.empty())
        {
            // Step 1: Column-wise reconfiguration
            ColumnWiseReconfiguration(solution_state, intermediate_grid);
            // Step 2: Row-wise reconfiguration
            RowWiseReconfiguration(solution_state, target_grid);
            return solution_state;
        }
    }

    // Both paths failed
    throw std::runtime_error("Two-step arbitrary reconfiguration failed. Cannot find a valid path.");
}

// Hybrid arbitrary reconfiguration (try two-step first, fallback to three-step)
State HybridArbitraryReconfiguration(vector<vector<int>> source_grid, vector<vector<int>> target_grid)
{
    // First, try the optimized two-step approach
    try
    {
        State two_step_result = TwoStepArbitraryReconfiguration(source_grid, target_grid);
        return two_step_result;
    }
    catch (const std::runtime_error &e)
    {
        logger &log = logger::get_instance();
        log.info("Two-step arbitrary reconfiguration failed: " + std::string(e.what()));
        State three_step_result = ThreeStepArbitraryReconfiguration(source_grid, target_grid);
        three_step_result.is_three_step_strategy_enabled = true;
        return three_step_result;
    }
}

// Hybrid arbitrary reconfiguration (try two-step first, fallback to three-step)
State GridReconfigurationBasedOnArbitraryReconfiguration(vector<vector<int>> source_grid)
{
    int h = source_grid.size();
    int w = source_grid[0].size();
    int atom_count = 0;
    for (int r = 0; r < h; ++r)
    {
        for (int c = 0; c < w; ++c)
        {
            atom_count += source_grid[r][c];
        }
    }
    // Define target grid (for example, a grid with all atoms in the first row)
    vector<vector<int>> target_grid(h, vector<int>(w, 0));
    const int L = sqrt(atom_count);
    int start_l = (w - L) / 2;
    for (int c = start_l; c < start_l + L; ++c)
    {
        for (int r = start_l; r < start_l + L; ++r)
        {
            target_grid[r][c] = 1;
        }
    }
    atom_count -= L * L;
    for (int r = 0; r < h; ++r)
    {
        for (int c = 0; c < w; ++c)
        {
            if (atom_count > 0 && target_grid[r][c] == 0)
            {
                target_grid[r][c] = 1;
                atom_count--;
            }
        }
    }

    State result_state = HybridArbitraryReconfiguration(source_grid, target_grid);
    return result_state;
}
