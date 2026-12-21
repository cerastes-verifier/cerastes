// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 2, 6: a pointer that changes in a loop, with `p != NULL` in the invariant
// Pre-registered from record 0076 (draft of 2026-12-21), before any run
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int dec(int x)
{
  return x > INT_MIN ? x - 1 : x;
}

int alternate(int n, int x)
    CERASTES_REQUIRES(0 <= n)
{
  int (*p)(int) = inc;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && p != NULL)
  CERASTES_DECREASES(n - i)
  for (; i < n; ++i) {
    x = p(x);
    p = x > 0 ? dec : inc;
  }
  return x;
}
