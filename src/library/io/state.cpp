#pragma once

#include <vector>
#include <stdexcept>
#include "env.cpp"
#include "nlohmann/json.hpp"
using json = nlohmann::json;

using namespace std;

typedef struct Move
{
  vector<int> old_row;
  vector<int> old_col;
  vector<int> new_row;
  vector<int> new_col;
} Move;

typedef struct State
{
  bool isValidSolution = false;
  vector<Move> placement;
} State;

void from_json(const json &j, Move &m)
{
  j.at("old_row").get_to(m.old_row);
  j.at("old_col").get_to(m.old_col);
  j.at("new_row").get_to(m.new_row);
  j.at("new_col").get_to(m.new_col);
}
void to_json(json &j, const Move &m)
{
  j = json{{"old_row", m.old_row}, {"old_col", m.old_col}, {"new_row", m.new_row}, {"new_col", m.new_col}};
}
void from_json(const json &j, State &s)
{
  j.at("isValidSolution").get_to(s.isValidSolution);
  j.at("placement").get_to(s.placement);
}
void to_json(json &j, const State &s)
{
  j = json{{"isValidSolution", s.isValidSolution}, {"placement", s.placement}};
}