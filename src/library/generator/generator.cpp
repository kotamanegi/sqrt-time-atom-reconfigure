#pragma once

#include <bits/stdc++.h>
#include "library/io/env.cpp"
#include "library/io/state.cpp"
#include "library/io/testcase_seed.cpp"
#include "library/generator/random.cpp"

ProblemInstances generate_testcase(TestcaseSeed test)
{
    init_xor128(test.seed);
    ProblemInstances instances;
    for (int i = 0; i < test.count; ++i)
    {
        Environment start;
        start.h = test.h;
        start.w = test.w;
        start.grid = vector<vector<int>>(test.h, vector<int>(test.w, 0));
        REP(i, test.h)
        {
            REP(j, test.w)
            {
                start.grid[i][j] = xor128() % 2;
            }
        }
        Environment target = start;
        target.grid = vector<vector<int>>(test.h, vector<int>(test.w, 0));

        int atom_count = 0;
        REP(i, test.h)
        {
            REP(j, test.w)
            {
                if (start.grid[i][j] == 1)
                {
                    atom_count++;
                }
            }
        }
        int small_grid_size = sqrt(atom_count);
        // start.h x start.w の中心に small_grid_size x small_grid_size の正方形を作る
        int start_x = (start.h - small_grid_size) / 2;
        int start_y = (start.w - small_grid_size) / 2;
        REP(i, small_grid_size)
        {
            REP(j, small_grid_size)
            {
                target.grid[start_x + i][start_y + j] = 1;
            }
        }

        int counter = 0;
        REP(i, test.h)
        {
            REP(j, test.w)
            {
                if (start.grid[i][j] == 1)
                {
                    counter++;
                }
                if (target.grid[i][j] == 1)
                {
                    counter--;
                }
            }
        }
        assert(counter >= 0);
        instances.instances.push_back({start, target});
    }
    return instances;
}