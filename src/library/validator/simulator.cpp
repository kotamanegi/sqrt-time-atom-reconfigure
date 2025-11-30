#pragma once

#include <vector>
#include <stdexcept>
#include "library/io/env.cpp"
#include "library/io/state.cpp"
#include "nlohmann/json.hpp"
using json = nlohmann::json;

using namespace std;

Environment simulate(Environment env, State state)
{
  vector<vector<int>> grid = env.grid;

  for (const auto &move : state.placement)
  {
    const int old_size = move.old_row.size();
    const int col_size = move.old_col.size();

    // 移動先の座標と値を記録
    vector<pair<pair<int, int>, int>> updates;
    updates.reserve(old_size * col_size);

    // 元の位置から原子を取得して0にする
    for (int i = 0; i < old_size; ++i)
    {
      for (int j = 0; j < col_size; ++j)
      {
        int atom_count = grid[move.old_row[i]][move.old_col[j]];
        if (atom_count > 0)
        {
          updates.push_back({{move.new_row[i], move.new_col[j]}, atom_count});
          grid[move.old_row[i]][move.old_col[j]] = 0;
        }
      }
    }

    // 新しい位置に原子を配置し、衝突チェック
    for (const auto &[pos, count] : updates)
    {
      grid[pos.first][pos.second] += count;
      if (grid[pos.first][pos.second] > 1)
      {
        throw runtime_error("Wrong move: multiple atoms in the same cell.");
      }
    }
  }
  return Environment{env.h, env.w, grid};
}
