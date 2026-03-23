#pragma once

#include "bits/stdc++.h"
#include "library/io/env.cpp"
#include "library/io/state.cpp"
#include "library/logger/logger.cpp"
#include "solution/proposed/alignment/alignment.cpp"
#include "solution/proposed/alignment/inverse_alignment.cpp"

// Row-wise reconfiguration: transforms source to target while preserving row sums
void RowWiseReconfiguration(State &source_state, vector<vector<int>> target_grid)
{
    const int h = source_state.grid.size();
    const int w = source_state.grid[0].size();

    // Verify constraint: same row sums
    for (int r = 0; r < h; ++r)
    {
        int source_row_sum = 0, target_row_sum = 0;
        for (int c = 0; c < w; ++c)
        {
            source_row_sum += source_state.grid[r][c];
            target_row_sum += target_grid[r][c];
        }
        if (source_row_sum != target_row_sum)
        {
            // Error: row sums don't match
            throw runtime_error("Row sums don't match");
        }
    }

    // Step 1: Left-align the source configuration
    LeftAlignment(source_state);
    // Step 2: Apply inverse left-align to reach target configuration
    InverseLeftAlignment(source_state, target_grid);
    return;
}

// Column-wise reconfiguration: transforms source to target while preserving column sums
void ColumnWiseReconfiguration(State &source_state, vector<vector<int>> target_grid)
{
    const int h = source_state.grid.size();
    const int w = source_state.grid[0].size();

    // Verify constraint: same column sums
    for (int c = 0; c < w; ++c)
    {
        int source_col_sum = 0, target_col_sum = 0;
        for (int r = 0; r < h; ++r)
        {
            source_col_sum += source_state.grid[r][c];
            target_col_sum += target_grid[r][c];
        }
        if (source_col_sum != target_col_sum)
        {
            // Error: column sums don't match
            throw runtime_error("Column sums don't match");
        }
    }

    // Step 1: Up-align the source configuration
    UpAlignment(source_state);
    // Step 2: Apply inverse up-align to reach target configuration
    InverseUpAlignment(source_state, target_grid);
    return;
}

// Optimized row-wise reconfiguration with "don't care" columns
// Only the leftmost 'columns_to_configure' columns are configured precisely
void PartialRowWiseReconfiguration(State &source_state, vector<vector<int>> target_grid, int columns_to_configure, bool use_peephole = true)
{
    const int h = source_state.grid.size();
    const int w = source_state.grid[0].size();

    // Verify constraint: same row sums for the specified columns
    for (int r = 0; r < h; ++r)
    {
        int source_row_sum = 0, target_row_sum = 0;
        for (int c = 0; c < w; ++c)
        {
            source_row_sum += source_state.grid[r][c];
        }
        for (int c = 0; c < columns_to_configure; ++c)
        {
            target_row_sum += target_grid[r][c];
        }
        if (source_row_sum < target_row_sum)
        {
            // Error: not enough atoms in source row
            throw runtime_error("Not enough atoms in source row for partial reconfiguration");
        }
    }

    // Step 1: Left-align the source configuration
    LeftAlignment(source_state);

    // Step 2: Create partial target for inverse alignment
    vector<vector<int>> partial_target_grid(h, vector<int>(w, 0));
    for (int r = 0; r < h; ++r)
    {
        // Copy the specified columns from target
        for (int c = 0; c < columns_to_configure && c < w; ++c)
        {
            partial_target_grid[r][c] = target_grid[r][c];
        }
        // Fill remaining positions with leftover atoms
        int atoms_used = 0;
        for (int c = 0; c < columns_to_configure && c < w; ++c)
        {
            atoms_used += partial_target_grid[r][c];
        }
        int total_atoms = 0;
        for (int c = 0; c < w; ++c)
        {
            total_atoms += source_state.grid[r][c];
        }
        int remaining_atoms = total_atoms - atoms_used;
        // Place remaining atoms in the rightmost positions
        for (int c = w - 1; c >= columns_to_configure && remaining_atoms > 0; --c)
        {
            partial_target_grid[r][c] = 1;
            remaining_atoms--;
        }
    }

    // Step 3: Apply inverse left-align to reach partial target configuration
    InverseLeftAlignment(source_state, partial_target_grid, use_peephole);
    return;
}

// Optimized column-wise reconfiguration with "don't care" rows
// Only the topmost 'rows_to_configure' rows are configured precisely
void PartialColumnWiseReconfiguration(State &source_state, vector<vector<int>> target_grid, int rows_to_configure)
{
    const int h = source_state.grid.size();
    const int w = source_state.grid[0].size();

    // Verify constraint: same column sums for the specified rows
    for (int c = 0; c < w; ++c)
    {
        int source_col_sum = 0, target_col_sum = 0;
        for (int r = 0; r < h; ++r)
        {
            source_col_sum += source_state.grid[r][c];
        }
        for (int r = 0; r < rows_to_configure; ++r)
        {
            target_col_sum += target_grid[r][c];
        }
        if (source_col_sum < target_col_sum)
        {
            // Error: not enough atoms in source column
            throw runtime_error("Not enough atoms in source column for partial reconfiguration");
        }
    }

    // Step 1: Up-align the source configuration
    UpAlignment(source_state);

    // Step 2: Create partial target for inverse alignment
    vector<vector<int>> partial_target_grid(h, vector<int>(w, 0));
    for (int c = 0; c < w; ++c)
    {
        // Copy the specified rows from target
        for (int r = 0; r < rows_to_configure && r < h; ++r)
        {
            partial_target_grid[r][c] = target_grid[r][c];
        }
        // Fill remaining positions with leftover atoms
        int atoms_used = 0;
        for (int r = 0; r < rows_to_configure && r < h; ++r)
        {
            atoms_used += partial_target_grid[r][c];
        }
        int total_atoms = 0;
        for (int r = 0; r < h; ++r)
        {
            total_atoms += source_state.grid[r][c];
        }
        int remaining_atoms = total_atoms - atoms_used;
        // Place remaining atoms in the bottommost positions
        for (int r = h - 1; r >= rows_to_configure && remaining_atoms > 0; --r)
        {
            partial_target_grid[r][c] = 1;
            remaining_atoms--;
        }
    }

    // Step 3: Apply inverse up-align to reach partial target configuration
    InverseUpAlignment(source_state, partial_target_grid);
    return;
}

State PartRowWiseReconfiguration(vector<vector<int>> start_grid, vector<vector<int>> target_grid)
{
    State state{vector<Move>(), start_grid};
    int h = start_grid.size();
    int w = start_grid[0].size();

    RowWiseReconfiguration(state, target_grid);
    return state;
}