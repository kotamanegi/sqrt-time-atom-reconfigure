#include "bits/stdc++.h"
#include "env.cpp"
#include "state.cpp"
#include "random.cpp"

using namespace std;
#define REP(a, b) for (int a = 0; a < b; ++a)

// grid size, n must be even.
State ejection_and_sorting(Environment env, State state)
{
  const int n = env.h;
  vector<Move> ans = state.placement;
  int cost = 0;
  vector<vector<int>> tenti;
  int sums = 0;
  vector<vector<int>> grids = simulate(env, state).grid;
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
  for (int i = maxs; i >= n / 2; --i)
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
  return State{ans};
}

int judge(Environment grid)
{
  const int n = grid.h;
  vector<vector<int>> grids = grid.grid;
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

State presorting(Environment env)
{
  const int n = env.h;
  Environment initial_env = env;
  State ans = {};

  REP(T, n)
  {
    for (int i = 0; i < n; ++i)
    {
      int cnter = 0;
      REP(j, n)
      {
        cnter += env.grid[j][i];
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
            p += env.grid[t][j];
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
            for (int p = 0; p < n; ++p)
            {
              if (env.grid[p][j] == 1 and env.grid[p][i] == 0)
              {
                pos.push_back({p, j});
                env.grid[p][i] = 1;
                env.grid[p][j] = 0;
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
            ans.placement.push_back(tea);
          }
        }
        else
        {
          // fetch from right.
          vector<pair<int, int>> pos;
          for (int j = i + 1; j < n; ++j)
          {
            for (int p = 0; p < n; ++p)
            {
              if (env.grid[p][j] == 1 and env.grid[p][i] == 0)
              {
                pos.push_back({p, j});
                env.grid[p][i] = 1;
                env.grid[p][j] = 0;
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
            ans.placement.push_back(pea);
          }
        }
      }
    }
    cerr << ans.placement.size() << endl;
    if (judge(simulate(initial_env, ans)))
      break;
  }
  return ans;
}

State yamanobori(Environment env, State state)
{
  init_xor128(2024);
  const int n = env.h;
  int cur_cost = ejection_and_sorting(env, state).placement.size();
  int step = 0;

  vector<vector<int>> grids = simulate(env, state).grid;
  REP(T, 1000)
  {
    int x = xor128() % (n - 1);
    // merge (x, x+1)
    int cnts[2] = {};
    State new_state = state;
    vector<vector<int>> new_grids = grids;
    vector<int> move_LtoR;
    vector<int> move_RtoL;
    for (int j = 0; j < n; ++j)
    {
      if (grids[j][x] == grids[j][x + 1])
        // does not change by move.
        continue;
      if (new_grids[j][x] == 1)
        swap(new_grids[j][x], new_grids[j][x + 1]);
      if (cnts[0] < cnts[1])
        swap(new_grids[j][x], new_grids[j][x + 1]);
      cnts[0] += new_grids[j][x];
      cnts[1] += new_grids[j][x + 1];
      if (grids[j][x] == 1 and new_grids[j][x + 1] == 1)
        move_LtoR.push_back(j);
      if (grids[j][x + 1] == 1 and new_grids[j][x] == 1)
        move_RtoL.push_back(j);
    }
    if (move_LtoR.size() > 0)
    {
      Move move;
      move.old_x = move_LtoR;
      move.old_y.push_back(x);
      move.new_x = move_LtoR;
      move.new_y.push_back(x + 1);
      new_state.placement.push_back(move);
    }
    if (move_RtoL.size() > 0)
    {
      Move move;
      move.old_x = move_RtoL;
      move.old_y.push_back(x + 1);
      move.new_x = move_RtoL;
      move.new_y.push_back(x);
      new_state.placement.push_back(move);
    }
    State finalize = ejection_and_sorting(env, new_state);
    int new_cost = finalize.placement.size();
    if (new_cost < cur_cost)
    {
      step++;
      grids = new_grids;
      cur_cost = new_cost;
      state = new_state;
    }
  }
  return state;
}

void validate(Environment env, State solution)
{
  const int n = env.h;
  vector<vector<int>> new_grid = simulate(env, solution).grid;
  REP(i, n)
  {
    REP(j, n)
    {
      assert(new_grid[i][j] == (i + 1) % 2);
    }
  }
}

int calc_new_method(istream &in, ostream &out)
{
  Environment env = input(in);
  State X = presorting(env);
  State Z = yamanobori(env, X);
  State solution = ejection_and_sorting(env, X);
  output(out, solution);
  validate(env, solution);
  return 0;
}
