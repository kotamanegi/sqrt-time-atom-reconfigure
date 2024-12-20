#pragma once

#include "bits/stdc++.h"

using namespace std;
#define REP(a, b) for (int a = 0; a < b; ++a)

unsigned long x, y, z, w;
bool initialized = false;
void init_xor128(int seed)
{
  x = seed, y = 362436069, z = 521288629, w = 88675123;
  initialized = true;
}
unsigned long xor128()
{
  if (!initialized)
    throw runtime_error("xor128 is not initialized.");
  unsigned long t = (x ^ (x << 11));
  x = y;
  y = z;
  z = w;
  return (w = (w ^ (w >> 19)) ^ (t ^ (t >> 8)));
}
