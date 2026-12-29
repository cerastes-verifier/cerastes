// expect: verified
// expect: native-ok
// mode: c++20
// Pins: record 0011 (6), ordinary code that the rule accepts: the same in C++ after <cassert>, with <climits>, <cstdint>, <atomic> and <algorithm> above.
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
    CERASTES_ENSURES(r, r == x)
{
  assert(x > 0);
  return x;  // <- fails
}

int main()
{
  return f(0);
}
