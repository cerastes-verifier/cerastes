// expect: error invariant-preserved @ L24
// mode: c23, c++20
// twin: tests/memory/fnptr_invariant_designator.c
// Pins: record 0076 item 2, 4: the body assigns a value the invariant does not allow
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
  CERASTES_INVARIANT(0 <= i && i <= n && (p == inc || p == dec))  // <- here
  CERASTES_DECREASES(n - i)
  for (; i < n; ++i) {
    x = p(x) / (i + 1);
    p = x > 0 ? dec : NULL;
  }
  return x;
}
