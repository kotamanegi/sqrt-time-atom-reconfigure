#pragma once

#include "bits/stdc++.h"

using namespace std;
#define REP(a, b) for (int a = 0; a < b; ++a)

class Xor128Generator
{
private:
  unsigned long x, y, z, w;
  bool initialized;

public:
  Xor128Generator() : initialized(false) {}

  Xor128Generator(unsigned int seed) : initialized(false)
  {
    init(seed);
  }

  void init(unsigned int seed)
  {
    x = seed;
    y = 362436069;
    z = 521288629;
    w = 88675123;
    initialized = true;
  }

  unsigned long next()
  {
    if (!initialized)
    {
      throw runtime_error("Xor128Generator is not initialized.");
    }
    unsigned long t = (x ^ (x << 11));
    x = y;
    y = z;
    z = w;
    return (w = (w ^ (w >> 19)) ^ (t ^ (t >> 8)));
  }
};