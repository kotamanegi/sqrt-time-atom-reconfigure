#pragma once

#include "bits/stdc++.h"
#include "library/io/env.cpp"
#include "library/io/state.cpp"
#include "library/logger/logger.cpp"
#include "solution/proposed/elementary_operations/elementary_operations.cpp"

void InverseLeftAlignment(State &left_aligned_state, vector<vector<int>> target_grid, bool use_peephole = true)
{
    const int h = left_aligned_state.grid.size();
    const int w = left_aligned_state.grid[0].size();
    vector<int> row_remaining_counter(h, 0);
    for (int r = 0; r < h; ++r)
    {
        for (int c = 0; c < w; ++c)
        {
            if (target_grid[r][c] == 1)
            {
                row_remaining_counter[r]++;
            }
        }
    }
    // 左から右へ反復してギャップを挿入
    for (int c = 0; c < w - 1; ++c)
    {
        vector<int> R, C;
        for (int j = c; j < w - 1; ++j)
        {
            C.push_back(j);
        }
        for (int r = 0; r < h; ++r)
        {
            if (target_grid[r][c] == 0) // ターゲットで空である必要がある位置
            {
                if (row_remaining_counter[r] == 0) // 行に残りの1がない場合
                {
                    continue; // ギャップを挿入しない
                }
                R.push_back(r);
            }
            else
            {
                // ターゲットで1がある場合、行の残りカウンターを減らす
                row_remaining_counter[r]--;
            }
        }
        if (use_peephole == false || (R.size() != 0 && C.size() != 0))
        {
            left_aligned_state.placement.push_back(Right(R, C)); // Right操作でギャップを挿入
        }
    }

    // 最終グリッドはターゲットグリッドと同じ
    left_aligned_state.grid = target_grid;
    return;
}

void InverseRightAlignment(State &right_aligned_state, vector<vector<int>> target_grid)
{
    const int h = right_aligned_state.grid.size();
    const int w = right_aligned_state.grid[0].size();
    vector<int> row_remaining_counter(h, 0);
    for (int r = 0; r < h; ++r)
    {
        for (int c = 0; c < w; ++c)
        {
            if (target_grid[r][c] == 1)
            {
                row_remaining_counter[r]++;
            }
        }
    }

    // 右から左へ反復してギャップを挿入
    for (int c = w - 1; c > 0; --c)
    {
        vector<int> R, C;
        for (int j = 1; j <= c; ++j)
        {
            C.push_back(j);
        }
        for (int r = 0; r < h; ++r)
        {
            if (target_grid[r][c] == 0) // ターゲットで空である必要がある位置
            {
                if (row_remaining_counter[r] == 0) // 行に残りの1がない場合
                {
                    continue; // ギャップを挿入しない
                }
                R.push_back(r);
            }
            else
            {
                // ターゲットで1がある場合、行の残りカウンターを減らす
                row_remaining_counter[r]--;
            }
        }
        if (R.size() != 0 && C.size() != 0)
        {
            right_aligned_state.placement.push_back(Left(R, C)); // Left操作でギャップを挿入
        }
    }

    // 最終グリッドはターゲットグリッドと同じ
    right_aligned_state.grid = target_grid;
    return;
}

void InverseUpAlignment(State &up_aligned_state, vector<vector<int>> target_grid)
{
    const int h = up_aligned_state.grid.size();
    const int w = up_aligned_state.grid[0].size();
    vector<int> col_remaining_counter(w, 0);
    for (int c = 0; c < w; ++c)
    {
        for (int r = 0; r < h; ++r)
        {
            if (target_grid[r][c] == 1)
            {
                col_remaining_counter[c]++;
            }
        }
    }

    // 上から下へ反復してギャップを挿入
    for (int r = 0; r < h - 1; ++r)
    {
        vector<int> R, C;
        for (int j = r; j < h - 1; ++j)
        {
            R.push_back(j);
        }
        for (int c = 0; c < w; ++c)
        {
            if (target_grid[r][c] == 0) // ターゲットで空である必要がある位置
            {
                if (col_remaining_counter[c] == 0) // 列に残りの1がない場合
                {
                    continue; // ギャップを挿入しない
                }
                C.push_back(c);
            }
            else
            {
                // ターゲットで1がある場合、列の残りカウンターを減らす
                col_remaining_counter[c]--;
            }
        }
        if (R.size() != 0 && C.size() != 0)
        {
            up_aligned_state.placement.push_back(Down(R, C)); // Down操作でギャップを挿入
        }
    }

    // 最終グリッドはターゲットグリッドと同じ
    up_aligned_state.grid = target_grid;
    return;
}

void InverseDownAlignment(State &down_aligned_state, vector<vector<int>> target_grid)
{
    const int h = down_aligned_state.grid.size();
    const int w = down_aligned_state.grid[0].size();
    vector<int> col_remaining_counter(w, 0);
    for (int c = 0; c < w; ++c)
    {
        for (int r = 0; r < h; ++r)
        {
            if (target_grid[r][c] == 1)
            {
                col_remaining_counter[c]++;
            }
        }
    }

    // 下から上へ反復してギャップを挿入
    for (int r = h - 1; r > 0; --r)
    {
        vector<int> R, C;
        for (int j = 1; j <= r; ++j)
        {
            R.push_back(j);
        }
        for (int c = 0; c < w; ++c)
        {
            if (target_grid[r][c] == 0) // ターゲットで空である必要がある位置
            {
                if (col_remaining_counter[c] == 0) // 列に残りの1がない場合
                {
                    continue; // ギャップを挿入しない
                }
                C.push_back(c);
            }
            else
            {
                // ターゲットで1がある場合、列の残りカウンターを減らす
                col_remaining_counter[c]--;
            }
        }
        if (R.size() != 0 && C.size() != 0)
        {
            down_aligned_state.placement.push_back(Up(R, C)); // Up操作でギャップを挿入
        }
    }

    // 最終グリッドはターゲットグリッドと同じ
    down_aligned_state.grid = target_grid;
    return;
}