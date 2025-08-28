#pragma once

#include "bits/stdc++.h"
#include "library/io/env.cpp"
#include "library/io/state.cpp"
#include "library/logger/logger.cpp"

// Gale-Ryser theorem implementation
class GaleRyser
{
public:
    // Check if a binary matrix with given row sums and column sums exists
    static bool CanConstruct(vector<int> row_sums, vector<int> column_sums)
    {
        int n = row_sums.size();
        if (n == 0 || column_sums.size() != n)
            return false;

        // Check total sum consistency
        int total_row_sum = 0, total_col_sum = 0;
        for (int i = 0; i < n; ++i)
        {
            total_row_sum += row_sums[i];
            total_col_sum += column_sums[i];
        }
        if (total_row_sum != total_col_sum)
            return false;

        // Sort column sums in non-increasing order
        vector<int> sorted_column_sums = column_sums;
        sort(sorted_column_sums.begin(), sorted_column_sums.end(), greater<int>());

        // Apply Gale-Ryser condition (Equation 2.1 in paper)
        for (int k = 1; k <= n; ++k)
        {
            int left_side = 0;
            for (int i = 0; i < k; ++i)
            {
                left_side += sorted_column_sums[i];
            }

            int right_side = 0;
            for (int i = 0; i < n; ++i)
            {
                right_side += min(row_sums[i], k);
            }

            if (left_side > right_side)
            {
                return false;
            }
        }

        return true;
    }

    // Construct a binary matrix with given row sums and column sums using greedy approach
    static vector<vector<int>> ConstructMatrix(vector<int> row_sums, vector<int> column_sums)
    {
        int n = row_sums.size();
        if (n == 0 || column_sums.size() != n)
        {
            return vector<vector<int>>();
        }

        // Check if construction is possible
        if (!CanConstruct(row_sums, column_sums))
        {
            return vector<vector<int>>();
        }

        // Initialize result matrix
        vector<vector<int>> result(n, vector<int>(n, 0));

        // Create priority queue for columns (index, remaining_sum)
        priority_queue<pair<int, int>> column_queue;
        for (int c = 0; c < n; ++c)
        {
            if (column_sums[c] > 0)
            {
                column_queue.push({column_sums[c], c});
            }
        }

        // Process each row
        for (int r = 0; r < n; ++r)
        {
            int atoms_to_place = row_sums[r];
            vector<pair<int, int>> temp_columns;

            // Place atoms in columns with highest remaining sums
            while (atoms_to_place > 0 && !column_queue.empty())
            {
                auto [remaining_sum, col_index] = column_queue.top();
                column_queue.pop();

                // Place atom at (r, col_index)
                result[r][col_index] = 1;
                atoms_to_place--;
                remaining_sum--;

                // Store updated column info
                if (remaining_sum > 0)
                {
                    temp_columns.push_back({remaining_sum, col_index});
                }
            }

            // Put updated columns back into priority queue
            for (auto [remaining_sum, col_index] : temp_columns)
            {
                column_queue.push({remaining_sum, col_index});
            }
        }

        return result;
    }
};
