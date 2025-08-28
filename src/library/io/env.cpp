#pragma once

#include "bits/stdc++.h"
#include "nlohmann/json.hpp"
#include "library/io/env.cpp"
#include "library/config/config.cpp"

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
  Environment target_for_arbitrary_reconfiguration;
  ProblemType problem_type;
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
  j = nlohmann::json{{"start", p.start}, {"target_for_arbitrary_reconfiguration", p.target_for_arbitrary_reconfiguration}, {"problem_type", p.problem_type}};
}

void from_json(const nlohmann::json &j, ProblemInstance &p)
{
  j.at("start").get_to(p.start);
  j.at("target_for_arbitrary_reconfiguration").get_to(p.target_for_arbitrary_reconfiguration);
  j.at("problem_type").get_to(p.problem_type);
}

void to_json(nlohmann::json &j, const ProblemInstances &p)
{
  j = nlohmann::json{{"instances", p.instances}};
}

void from_json(const nlohmann::json &j, ProblemInstances &p)
{
  j.at("instances").get_to(p.instances);
}
