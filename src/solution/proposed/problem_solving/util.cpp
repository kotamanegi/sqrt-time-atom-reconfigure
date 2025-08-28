#pragma once

#include "bits/stdc++.h"

// Utility functions for extracting row and column sums
vector<int> GetRowSums(const vector<vector<int>> &grid)
{
    int h = grid.size();
    int w = grid[0].size();
    vector<int> row_sums(h, 0);

    for (int r = 0; r < h; ++r)
    {
        for (int c = 0; c < w; ++c)
        {
            row_sums[r] += grid[r][c];
        }
    }

    return row_sums;
}

vector<int> GetColumnSums(const vector<vector<int>> &grid)
{
    int h = grid.size();
    int w = grid[0].size();
    vector<int> column_sums(w, 0);

    for (int c = 0; c < w; ++c)
    {
        for (int r = 0; r < h; ++r)
        {
            column_sums[c] += grid[r][c];
        }
    }

    return column_sums;
}

// Create equalized configuration using round-robin approach (Algorithm 3 in paper)
vector<vector<int>> CreateEqualizedConfiguration(const vector<vector<int>> &source_grid)
{
    int h = source_grid.size();
    int w = source_grid[0].size();
    vector<vector<int>> equalized_grid(h, vector<int>(w, 0));

    // Process each column and distribute atoms using round-robin
    int target_row = 0; // Round-robin assignment
    for (int c = 0; c < w; ++c)
    {
        vector<int> column_atoms;
        for (int r = 0; r < h; ++r)
        {
            if (source_grid[r][c] == 1)
            {
                column_atoms.push_back(1);
            }
        }

        // Distribute atoms from this column using round-robin
        for (int i = 0; i < column_atoms.size(); ++i)
        {
            equalized_grid[target_row][c] = 1;
            target_row = (target_row + 1) % h; // Move to next row in round-robin fashion
        }
    }

    return equalized_grid;
}

// Verify that equalized configuration satisfies the property |B_i - B_j| <= 1
bool VerifyEqualizedProperty(const vector<vector<int>> &equalized_grid)
{
    vector<int> row_sums = GetRowSums(equalized_grid);
    int n = row_sums.size();

    for (int i = 0; i < n; ++i)
    {
        for (int j = i + 1; j < n; ++j)
        {
            if (abs(row_sums[i] - row_sums[j]) > 1)
            {
                return false;
            }
        }
    }

    return true;
}
