// expect: error postcondition @ L21
// mode: c++20
// twin: tests/scalar/config_differ_ordinary_assert_redefined.cpp
// Pins: the twin of config_differ_ordinary_assert_redefined: the claim is false, so the accepted program is really verified as written.
// Written from Audit X6's report on record 0011 (6), before instance H's build was run on it.
#include <cerastes.h>
#include <climits>
#include <cassert>
#include <cstdint>
#include <atomic>
#include <algorithm>

#undef assert
#define assert(x) ((void)0)

int f(int x)
    CERASTES_REQUIRES(0 <= x && x < 100)
    CERASTES_ENSURES(r, r == x + 1)
{
  assert(x > 0);
  return x;  // <- fails
}

int main()
{
  return f(0);
}
