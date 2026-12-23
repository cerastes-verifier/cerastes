// expect: error postcondition @ L30
// mode: c23, c++20
// twin: tests/memory/fnptr_result_values.c
// Pins: R9: a function the `ensures` does not name is returned
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int (*unop)(int);

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

static int dec(int x)
{
  return x > INT_MIN ? x - 1 : x;
}

static int neg(int x)
{
  return x > INT_MIN ? -x : x;
}

static unop pick(int k)
    CERASTES_ENSURES(r, r == inc || r == dec)
{
  return k > 0 ? inc : neg;  // <- here
}

int use(int k, int x)
{
  return pick(k)(x);
}
