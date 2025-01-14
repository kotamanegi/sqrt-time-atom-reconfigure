#pragma once

#include "bits/stdc++.h"
#include "library/io/env.cpp"
#include "library/io/state.cpp"
#include "library/logger/logger.cpp"

using namespace std;
#define REP(a, b) for (int a = 0; a < b; ++a)

State row_rearrangement(Environment start, Environment target)
{
  // assertion
  for (int i = 0; i < start.h; ++i)
  {
    int count[2] = {0, 0};
    for (int j = 0; j < start.w; ++j)
    {
      count[0] += start.grid[i][j];
      count[1] += target.grid[i][j];
    }
    if (count[0] != count[1])
    {
      logging.fatal("The number of 1s in the row " + to_string(i) + " is different between start and target.");
      throw runtime_error("The number of 1s in the row " + to_string(i) + " is different between start and target.");
    }
  }

  // starting row rearrangement

  vector<Move> moves;
  // gather to left.
  for (int col_border = start.w - 2; col_border >= 0; --col_border)
  {
    Move move;
    // Left-shift operator for the selected row (which will be determined later).
    for (int col = col_border + 1; col < start.w; ++col)
    {
      move.old_col.push_back(col);
      move.new_col.push_back(col - 1);
    }
    // Select the row to be moved.
    for (int row = 0; row < start.h; ++row)
    {
      if (start.grid[row][col_border] == 0)
      {
        // Here the row is selected because the site is empty -- atoms in the right will be slided to this site.
        move.old_row.push_back(row);
        move.new_row.push_back(row);
      }
    }
    moves.push_back(move);
  }

  // determine where to shift to right.
  // If we can assure that there's no atom, we don't need to shift.
  int rightmost_required_shift = start.w - 1;
  for (int col = start.w - 1; col >= 1; --col)
  {
    bool is_empty = true;
    for (int row = 0; row < start.h; ++row)
    {
      if (target.grid[row][col] == 1)
      {
        is_empty = false;
        break;
      }
    }
    if (is_empty)
    {
      rightmost_required_shift = col - 1;
    }
    else
    {
      break;
    }
  }

  // shift to right.
  for (int col_border = 0; col_border < rightmost_required_shift; ++col_border)
  {
    Move move;
    // Right-shift operator for the selected row (which will be determined later).
    for (int col = col_border; col < start.w - 1; ++col)
    {
      move.old_col.push_back(col);
      move.new_col.push_back(col + 1);
    }
    // Select the row to be moved.
    for (int row = 0; row < start.h; ++row)
    {
      if (target.grid[row][col_border] == 0)
      {
        // ! This is the key point. The row is selected because the site is expected not to be filled -- atoms will be slided to this site.
        move.old_row.push_back(row);
        move.new_row.push_back(row);
      }
    }
    moves.push_back(move);
  }

  return State{false, moves};
}

// this function is almost same as row_rearrangement, but the direction of the shift is different.
State col_arrangement(Environment start, Environment target)
{
  // assertion
  for (int i = 0; i < start.w; ++i)
  {
    int count[2] = {0, 0};
    for (int j = 0; j < start.h; ++j)
    {
      count[0] += start.grid[j][i];
      count[1] += target.grid[j][i];
    }
    if (count[0] != count[1])
    {
      logging.fatal("The number of 1s in the column " + to_string(i) + " is different between start and target.");
      throw runtime_error("The number of 1s in the column " + to_string(i) + " is different between start and target.");
    }
  }

  // starting row rearrangement

  vector<Move> moves;
  // gather to top.
  for (int row_border = start.h - 2; row_border >= 0; --row_border)
  {
    Move move;
    // Up-shift operator for the selected column (which will be determined later).
    for (int row = row_border + 1; row < start.h; ++row)
    {
      move.old_row.push_back(row);
      move.new_row.push_back(row - 1);
    }
    // Select the column to be moved.
    for (int col = 0; col < start.w; ++col)
    {
      if (start.grid[row_border][col] == 0)
      {
        // Here the column is selected because the site is empty -- atoms in the right will be slided to this site.
        move.old_col.push_back(col);
        move.new_col.push_back(col);
      }
    }
    moves.push_back(move);
  }

  // determine where to shift to bottom.
  // If we can assure that there's no atom, we don't need to shift.
  int bottom_required_shift = start.h - 1;
  for (int row = start.h - 1; row >= 1; --row)
  {
    bool is_empty = true;
    for (int col = 0; col < start.w; ++col)
    {
      if (target.grid[row][col] == 1)
      {
        is_empty = false;
        break;
      }
    }
    if (is_empty)
    {
      bottom_required_shift = row - 1;
    }
    else
    {
      break;
    }
  }

  // shift to bottom.
  for (int row_border = 0; row_border < bottom_required_shift; ++row_border)
  {
    Move move;
    // Down-shift operator for the selected column (which will be determined later).
    for (int row = row_border; row < start.h - 1; ++row)
    {
      move.old_row.push_back(row);
      move.new_row.push_back(row + 1);
    }
    // Select the column to be moved.
    for (int col = 0; col < start.w; ++col)
    {
      if (target.grid[row_border][col] == 0)
      {
        // ! This is the key point. The column is selected because the site is expected not to be filled -- atoms will be slided to this site.
        move.old_col.push_back(col);
        move.new_col.push_back(col);
      }
    }
    moves.push_back(move);
  }
  return State{false, moves};
}

vector<vector<int>> create_intermediate_state(Environment env, vector<vector<int>> start, vector<vector<int>> target)
{
  std::vector<std::pair<int, int>> target_fill_choice;
  for (int col = 0; col < env.w; ++col)
  {
    int cnt = 0;
    for (int row = 0; row < env.h; ++row)
    {
      if (target[row][col] == 1)
      {
        cnt++;
      }
    }
    target_fill_choice.push_back(make_pair(cnt, col));
  }
  sort(target_fill_choice.begin(), target_fill_choice.end());
  reverse(target_fill_choice.begin(), target_fill_choice.end());

  priority_queue<pair<int, int>> pq;
  for (int row = 0; row < env.h; ++row)
  {
    int cnt = 0;
    for (int col = 0; col < env.w; ++col)
    {
      if (start[row][col] == 1)
      {
        cnt++;
      }
    }
    if (cnt != 0)
    {
      pq.push(make_pair(cnt, row));
    }
  }
  std::vector<std::vector<int>> result(env.h, vector<int>(env.w, 0));

  for (auto [cnt, col] : target_fill_choice)
  {
    vector<pair<int, int>> nexts;
    REP(i, cnt)
    {
      if (pq.empty())
      {
        // try to create initial state
        throw runtime_error("No enough atoms to fill the target.");
      }
      auto [atom_remaining, row] = pq.top();
      pq.pop();
      result[row][col] = 1;
      nexts.push_back(make_pair(atom_remaining - 1, row));
    }
    for (auto [atom_remaining, row] : nexts)
    {
      if (atom_remaining > 0)
      {
        pq.push(make_pair(atom_remaining, row));
      }
    }
  }

  while (!pq.empty())
  {
    auto [atom_remaining, row] = pq.top();
    pq.pop();
    int ok = 0;
    // fill from the left since it's the nearest position.
    for (int j = 0; j < env.w; ++j)
    {
      if (result[row][j] == 0)
      {
        result[row][j] = 1;
        atom_remaining--;
        ok = 1;
        break;
      }
    }
    if (ok == 0)
    {
      throw runtime_error("No enough space to fill the target.");
    }
    if (atom_remaining >= 1)
    {
      pq.push(make_pair(atom_remaining, row));
    }
  }
  return result;
}
