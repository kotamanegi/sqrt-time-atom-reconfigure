#pragma once

#include "bits/stdc++.h"
#include "library/io/env.cpp"
#include "library/io/state.cpp"
#include "library/logger/logger.cpp"

Move Left(vector<int> R, vector<int> C)
{
    Move move;
    for (int i = 0; i < R.size(); ++i)
    {
        move.old_row.push_back(R[i]);
        move.new_row.push_back(R[i]);
    }
    for (int i = 0; i < C.size(); ++i)
    {
        move.old_col.push_back(C[i]);
        move.new_col.push_back(C[i] - 1);
    }
    return move;
}

Move Right(vector<int> R, vector<int> C)
{
    Move move;
    for (int i = 0; i < R.size(); ++i)
    {
        move.old_row.push_back(R[i]);
        move.new_row.push_back(R[i]);
    }
    for (int i = 0; i < C.size(); ++i)
    {
        move.old_col.push_back(C[i]);
        move.new_col.push_back(C[i] + 1);
    }
    return move;
}

Move Up(vector<int> R, vector<int> C)
{
    Move move;
    for (int i = 0; i < R.size(); ++i)
    {
        move.old_row.push_back(R[i]);
        move.new_row.push_back(R[i] - 1);
    }
    for (int i = 0; i < C.size(); ++i)
    {
        move.old_col.push_back(C[i]);
        move.new_col.push_back(C[i]);
    }
    return move;
}

Move Down(vector<int> R, vector<int> C)
{
    Move move;
    for (int i = 0; i < R.size(); ++i)
    {
        move.old_row.push_back(R[i]);
        move.new_row.push_back(R[i] + 1);
    }
    for (int i = 0; i < C.size(); ++i)
    {
        move.old_col.push_back(C[i]);
        move.new_col.push_back(C[i]);
    }
    return move;
}