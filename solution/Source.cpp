#pragma once

#include "bits/stdc++.h"
using namespace std;
#define REP(a, b) for (int a = 0; a < b; ++a)

unsigned long x, y, z, w;
void init_xor128(int seed)
{
  x = seed, y = 362436069, z = 521288629, w = 88675123;
}
unsigned long xor128()
{
  unsigned long t = (x ^ (x << 11));
  x = y;
  y = z;
  z = w;
  return (w = (w ^ (w >> 19)) ^ (t ^ (t >> 8)));
}

// grid size, n must be even.
const int n = 20;
const int spot = n / 2;
vector<vector<int>> generate_testcase(int seed)
{
  init_xor128(seed);
  vector<vector<int>> grids(n, vector<int>(n, 0));
  while (true)
  {
    int count = 0;
    REP(i, n)
    {
      REP(j, n)
      {
        grids[i][j] = xor128() % 2;
        count += grids[i][j];
      }
    }
    if (count >= n * n / 2)
      break;
  }
  return grids;
}

typedef struct Move
{
  vector<int> old_x;
  vector<int> old_y;
  vector<int> new_x;
  vector<int> new_y;
} Move;

typedef struct Solution
{
  vector<Move> placement;
} Solution;

pair<int, vector<Move>> ejection_and_sorting(vector<vector<int>> grids)
{
  vector<Move> ans;
  int cost = 0;
  vector<vector<int>> tenti;
  int sums = 0;
  REP(j, n)
  {
    vector<int> a;
    REP(i, n)
    {
      if (grids[i][j] == 1)
        a.push_back(i);
    }
    tenti.push_back(a);
  }
  // ejection.
  int maxs = 0;
  REP(i, n)
  {
    maxs = max(maxs, (int)tenti[i].size());
  }
  // 書かれていないが最適化した: ejection時に動きが最小となるよう設計
  for (int i = maxs; i >= spot; --i)
  {
    int min_move = n;
    for (int j = 0; j < n; ++j)
    {
      if (tenti[j].size() <= i)
        continue;
      min_move = min(min_move, tenti[j][i]);
    }
    cost += n - min_move; // 下に落とすまでの時間
    for (int row = min_move; row < n; ++row)
    {
      Move target;
      target.old_x.push_back(row);
      for (int col = 0; col < n; ++col)
      {
        if (tenti[col].size() <= i)
          continue;
        if (tenti[col][i] <= row)
        {
          target.old_y.push_back(col);
        }
      }
      target.new_x.push_back(row + 1);
      target.new_y = target.old_y;
      ans.push_back(target);
    }
  }

  // 上に移動
  for (int target = 0; target < n / 2; ++target)
  {
    int max_move = target * 2;
    REP(j, n)
    {
      if (tenti[j].size() < target)
      {
        cout << j << endl;
        throw runtime_error("Wrong!");
      }
      max_move = max(max_move, tenti[j][target]);
    }
    cost += max_move - target * 2; // 一致させる時間
    for (int row = max_move; row > target * 2; --row)
    {
      Move t;
      t.old_x.push_back(row);
      for (int col = 0; col < n; ++col)
      {
        if (tenti[col].size() <= target)
          continue;
        if (tenti[col][target] >= row)
        {
          t.old_y.push_back(col);
        }
      }
      t.new_x.push_back(row - 1);
      t.new_y = t.old_y;
      ans.push_back(t);
    }
  }
  // 下に移動
  for (int target = n / 2 - 1; target >= 0; --target)
  {
    int min_move = target * 2;
    REP(j, n)
    {
      if (tenti[j].size() < target)
      {
        cout << j << endl;
        throw runtime_error("Wrong!");
      }
      min_move = min(min_move, tenti[j][target]);
    }
    cost += target * 2 - min_move; // 一致させる時間
    for (int row = min_move; row < target * 2; ++row)
    {
      Move t;
      t.old_x.push_back(row);
      for (int col = 0; col < n; ++col)
      {
        if (tenti[col].size() <= target)
          continue;
        if (tenti[col][target] <= row)
        {
          t.old_y.push_back(col);
        }
      }
      t.new_x.push_back(row + 1);
      t.new_y = t.old_y;
      ans.push_back(t);
    }
  }
  return {cost, ans};
}

int judge(vector<vector<int>> grids)
{
  for (int i = 0; i < n; ++i)
  {
    int cnter = 0;
    REP(j, n)
    {
      cnter += grids[j][i];
    }
    if (cnter < n / 2)
      return false;
  }
  return true;
}
pair<vector<Move>, vector<vector<int>>> presorting(vector<vector<int>> grids)
{
  vector<Move> ans;
  int cost = 0;
  REP(T, 20)
  {
    for (int i = 0; i < n; ++i)
    {
      int cnter = 0;
      REP(j, n)
      {
        cnter += grids[j][i];
      }
      if (cnter < n / 2)
      {
        // need to gather around!

        // determine side:
        int surplus[2] = {};
        REP(j, n)
        {
          if (j == i)
            continue;
          int p = 0;
          REP(t, n)
          {
            p += grids[t][j];
          }
          if (j < i)
            surplus[0] += p - n / 2;
          else
            surplus[1] += p - n / 2;
        }
        if (surplus[0] > surplus[1])
        {
          // fetch from left.
          vector<pair<int, int>> pos;
          for (int j = i - 1; j >= 0; --j)
          {
            cost++;
            for (int p = 0; p < n; ++p)
            {
              if (grids[p][j] == 1 and grids[p][i] == 0)
              {
                pos.push_back({p, j});
                grids[p][i] = 1;
                grids[p][j] = 0;
                cnter++;
                if (cnter >= n / 2)
                  break;
              }
            }
            if (cnter >= n / 2)
              break;
          }
          for (int t = pos.back().second; t < i; ++t)
          {
            Move tea;
            tea.old_y.push_back(t);
            tea.new_y.push_back(t + 1);
            REP(p, pos.size())
            {
              if (pos[p].second <= t)
              {
                tea.old_x.push_back(pos[p].first);
              }
            }
            tea.new_x = tea.old_x;
            ans.push_back(tea);
          }
        }
        else
        {
          // fetch from right.
          vector<pair<int, int>> pos;
          for (int j = i + 1; j < n; ++j)
          {
            cost++;
            for (int p = 0; p < n; ++p)
            {
              if (grids[p][j] == 1 and grids[p][i] == 0)
              {
                pos.push_back({p, j});
                grids[p][i] = 1;
                grids[p][j] = 0;
                cnter++;
                if (cnter >= n / 2)
                  break;
              }
            }
            if (cnter >= n / 2)
              break;
          }
          for (int t = pos.back().second; t > i; --t)
          {
            Move pea;
            pea.old_y.push_back(t);
            pea.new_y.push_back(t - 1);
            REP(j, pos.size())
            {
              if (pos[j].second >= t)
              {
                pea.old_x.push_back(pos[j].first);
              }
            }
            pea.new_x = pea.old_x;
            ans.push_back(pea);
          }
        }
      }
    }
    if (judge(grids))
      break;
  }
  if (judge(grids) == false)
    return {{}, grids};
  return {ans, grids};
}

vector<vector<int>> simulate(vector<vector<int>> grid, vector<Move> moves)
{
  for (auto move : moves)
  {
    REP(i, n)
    {
      REP(j, n)
      {
        if (grid[i][j] == 1)
          cout << "o";
        else
          cout << "x";
      }
      cout << endl;
    }
    for (int i = 0; i < move.old_x.size(); ++i)
    {
      for (int j = 0; j < move.old_y.size(); ++j)
      {
        cerr << move.new_x[i] << " " << move.new_y[j] << " " << move.old_x[i] << " " << move.old_y[j] << endl;
        if (move.new_x[i] != n)
        {
          grid[move.new_x[i]][move.new_y[j]] += grid[move.old_x[i]][move.old_y[j]];
          if (grid[move.new_x[i]][move.new_y[j]] == 2)
          {
            throw runtime_error("Wrong!");
          }
        } // そうでないならejection
        grid[move.old_x[i]][move.old_y[j]] = 0;
      }
    }
  }
  return grid;
}

pair<int, vector<vector<int>>> yamanobori(vector<vector<int>> grids)
{
  int cur_cost = ejection_and_sorting(grids).first;
  int step = 0;
  REP(T, 1000)
  {
    int x = xor128() % (n - 1);
    // merge (x, x+1)
    int cnts[2] = {};
    vector<vector<int>> new_grids = grids;
    for (int j = 0; j < n; ++j)
    {
      if (grids[j][x] == 1)
        swap(grids[j][x], grids[j][x + 1]);
      if (cnts[0] < cnts[1])
        swap(grids[j][x], grids[j][x + 1]);
      cnts[0] += grids[j][x];
      cnts[1] += grids[j][x + 1];
    }
    int new_cost = ejection_and_sorting(new_grids).first + 2;
    if (new_cost < cur_cost)
    {
      step++;
      grids = new_grids;
      cur_cost = new_cost;
    }
  }
  return {2 * step, grids};
}

void validate(vector<vector<int>> grid, vector<Move> target)
{
  vector<vector<int>> new_grid = simulate(grid, target);
  REP(i, n)
  {
    REP(j, n)
    {
      assert(new_grid[i][j] == (i + 1) % 2);
    }
  }
}

int calc_old_method(int seed)
{
  vector<vector<int>> grid = generate_testcase(seed);
  auto X = presorting(grid);
  if (X.first.size() == 0)
    return -1;
  auto Y = ejection_and_sorting(X.second);
  vector<Move> solution;
  for (auto x : X.first)
  {
    solution.push_back(x);
  }
  for (auto x : Y.second)
  {
    solution.push_back(x);
  }
  validate(grid, solution);
  return X.first.size() + Y.first;
}

int calc_new_method(int seed)
{
  vector<vector<int>> grid = generate_testcase(seed);
  auto X = presorting(grid);
  if (X.first.size() == -1)
    return -1;
  auto Z = yamanobori(X.second);
  auto Y = ejection_and_sorting(Z.second);
  validate(Z.second, Y.second);
  return X.first.size() + Y.first + Z.first;
}

int main()
{
  int seed = 0;
  int old_avg = 0;
  int cannot = 0;
  int new_avg = 0;
  REP(i, 1000)
  {
    int old = calc_old_method(seed);
    if (old == -1)
    {
      cannot++;
      cout << "Skipped" << endl;
    }
    else
    {
      int Tea = calc_new_method(seed);
      old_avg += old;
      new_avg += Tea;
      cout << seed << ": " << old << " -> " << Tea << endl;
    }
    seed++;
  }
  cout << endl;
  cout << "old avg: " << old_avg / (double)(1000 - cannot) << endl;
  cout << "new avg: " << new_avg / (double)(1000 - cannot) << endl;
  cout << "out of " << 1000 - cannot << " cases" << endl;
  return 0;
}
