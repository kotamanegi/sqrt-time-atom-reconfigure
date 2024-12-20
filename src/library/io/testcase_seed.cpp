#pragma once

#include "bits/stdc++.h"
#include "nlohmann/json.hpp"
using namespace std;

typedef struct TestcaseSeed
{
  int h;
  int w;
  int count;
  int seed;
} TestcaseSeed;

void to_json(json &j, const TestcaseSeed &t)
{
  j = json{{"h", t.h}, {"w", t.w}, {"count", t.count}, {"seed", t.seed}};
}
void from_json(const json &j, TestcaseSeed &t)
{
  j.at("h").get_to(t.h);
  j.at("w").get_to(t.w);
  j.at("count").get_to(t.count);
  j.at("seed").get_to(t.seed);
}