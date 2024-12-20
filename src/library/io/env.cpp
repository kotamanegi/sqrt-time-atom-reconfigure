#pragma once

#include "bits/stdc++.h"
#include "nlohmann/json.hpp"
using namespace std;

typedef struct Environment
{
  int h;
  int w;
  vector<vector<int>> grid;
} Environment;

typedef struct ProblemInstance
{
  Environment start;
  Environment target;
} ProblemInstance;

typedef struct ProblemInstances
{
  vector<ProblemInstance> instances;
} ProblemInstances;

void to_json(nlohmann::json &j, const Environment &e)
{
  j = nlohmann::json{{"h", e.h}, {"w", e.w}, {"grid", e.grid}};
}

void from_json(const nlohmann::json &j, Environment &e)
{
  j.at("h").get_to(e.h);
  j.at("w").get_to(e.w);
  j.at("grid").get_to(e.grid);
}

void to_json(nlohmann::json &j, const ProblemInstance &p)
{
  j = nlohmann::json{{"start", p.start}, {"target", p.target}};
}

void from_json(const nlohmann::json &j, ProblemInstance &p)
{
  j.at("start").get_to(p.start);
  j.at("target").get_to(p.target);
}

void to_json(nlohmann::json &j, const ProblemInstances &p)
{
  j = nlohmann::json{{"instances", p.instances}};
}

void from_json(const nlohmann::json &j, ProblemInstances &p)
{
  j.at("instances").get_to(p.instances);
}
