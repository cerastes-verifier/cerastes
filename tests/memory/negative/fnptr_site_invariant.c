// expect: error function-type:precondition @ L24
// mode: c23, c++20
// twin: tests/memory/fnptr_invariant_designator.c
// Pins: record 0076 item 4, 5: the conversion site in a loop invariant is read: the implementer needs `x > 0`
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int pos(int x)
    CERASTES_REQUIRES(x > 0)
{
  return x;
}

int count(int (*f)(int), int n)
    CERASTES_REQUIRES(0 <= n && f == inc)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && f != pos)  // <- here
  CERASTES_DECREASES(n - i)
  for (; i < n; ++i) {
  }
  return i;
}
