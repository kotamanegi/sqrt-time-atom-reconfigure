#pragma once

#include "bits/stdc++.h"
#include "library/io/env.cpp"
#include "library/io/state.cpp"
#include "library/logger/logger.cpp"
#include "solution/proposed/elementary_operations/elementary_operations.cpp"

void LeftAlignment(State &state)
{
    const int h = state.grid.size();
    const int w = state.grid[0].size();
    for (int c = w - 2; c >= 0; --c)
    {
        vector<int> R, C;
        for (int j = c + 1; j < w; ++j)
        {
            C.push_back(j);
        }
        for (int r = 0; r < h; ++r)
        {
            if (state.grid[r][c] == 0)
            {
                R.push_back(r);
            }
        }
        if (R.size() != 0 && C.size() != 0)
        {
            state.placement.push_back(Left(R, C));
        }
    }
    vector<vector<int>> new_grid(h, vector<int>(w, 0));
    for (int r = 0; r < h; ++r)
    {
        int counter = 0;
        for (int c = 0; c < w; ++c)
        {
            if (state.grid[r][c] == 1)
            {
                counter++;
            }
        }
        for (int c = 0; c < counter; ++c)
        {
            new_grid[r][c] = 1;
        }
    }
    state.grid = new_grid;
    return;
}

void RightAlignment(State &state)
{
    const int h = state.grid.size();
    const int w = state.grid[0].size();
    for (int c = 1; c < w; ++c)
    {
        vector<int> R, C;
        for (int j = 0; j < c; ++j)
        {
            C.push_back(j);
        }
        for (int r = 0; r < h; ++r)
        {
            if (state.grid[r][c] == 0)
            {
                R.push_back(r);
            }
        }
        if (R.size() != 0 && C.size() != 0)
        {
            state.placement.push_back(Right(R, C));
        }
    }
    vector<vector<int>> new_grid(h, vector<int>(w, 0));
    for (int r = 0; r < h; ++r)
    {
        int counter = 0;
        for (int c = 0; c < w; ++c)
        {
            if (state.grid[r][c] == 1)
            {
                counter++;
            }
        }
        for (int c = w - counter; c < w; ++c)
        {
            new_grid[r][c] = 1;
        }
    }
    state.grid = new_grid;
    return;
}

void UpAlignment(State &state, bool use_peephole = true)
{
    const int h = state.grid.size();
    const int w = state.grid[0].size();
    for (int r = h - 2; r >= 0; --r)
    {
        vector<int> R, C;
        for (int j = r + 1; j < h; ++j)
        {
            R.push_back(j);
        }
        for (int c = 0; c < w; ++c)
        {
            if (state.grid[r][c] == 0)
            {
                C.push_back(c);
            }
        }
        if (R.size() != 0 && C.size() != 0)
        {
            state.placement.push_back(Up(R, C));
        }
    }
    vector<vector<int>> new_grid(h, vector<int>(w, 0));
    for (int c = 0; c < w; ++c)
    {
        int counter = 0;
        for (int r = 0; r < h; ++r)
        {
            if (state.grid[r][c] == 1)
            {
                counter++;
            }
        }
        for (int r = 0; r < counter; ++r)
        {
            new_grid[r][c] = 1;
        }
    }
    if (use_peephole == false)
    {
        for (int r = 0; r < h - 1; ++r)
        {
            state.placement.push_back(Down({r}, {}));
        }
    }
    state.grid = new_grid;
    return;
}

void DownAlignment(State &state)
{
    const int h = state.grid.size();
    const int w = state.grid[0].size();
    for (int r = 1; r < h; ++r)
    {
        vector<int> R, C;
        for (int j = 0; j < r; ++j)
        {
            R.push_back(j);
        }
        for (int c = 0; c < w; ++c)
        {
            if (state.grid[r][c] == 0)
            {
                C.push_back(c);
            }
        }
        if (R.size() != 0 && C.size() != 0)
        {
            state.placement.push_back(Down(R, C));
        }
    }
    vector<vector<int>> new_grid(h, vector<int>(w, 0));
    for (int c = 0; c < w; ++c)
    {
        int counter = 0;
        for (int r = 0; r < h; ++r)
        {
            if (state.grid[r][c] == 1)
            {
                counter++;
            }
        }
        for (int r = h - counter; r < h; ++r)
        {
            new_grid[r][c] = 1;
        }
    }
    state.grid = new_grid;
    return;
}