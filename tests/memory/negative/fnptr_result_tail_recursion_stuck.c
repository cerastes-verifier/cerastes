// expect: error termination @ L25
// mode: c23, c++20
// twin: tests/memory/fnptr_result_tail_recursion.c
// Pins: R9: the measure does not decrease
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int (*unop)(int);

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

static unop pick(unsigned k)
    CERASTES_DECREASES(k)
    CERASTES_ENSURES(r, r == inc)
{
  if (k == 0U)
  {
    return inc;
  }
  return pick(k);  // <- here
}

int use(int x)
{
  return pick(3U)(x);
}
