// expect: error invariant-preserved @ L24
// mode: c23, c++20
// twin: tests/memory/fnptr_invariant_designator.c
// Pins: record 0076 item 4: a designator under `!=` in a loop invariant: the body makes the pointer that function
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

int count(int (*f)(int), int n)
    CERASTES_REQUIRES(0 <= n && f == inc)
{
  int i = 0;
  int share = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && f != dec)  // <- here
  CERASTES_DECREASES(n - i)
  for (; i < n; ++i) {
    share = 100 / (i + 1);
    f = dec;
  }
  return f != NULL ? share : 0;
}
