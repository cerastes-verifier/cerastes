// expect: error check @ L34
// mode: c23, c++20
// twin: tests/memory/fnptr_forall_check.c
// Pins: R6 O1: the checked table has a null element
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int unop_fn(int);

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

static int dec(int x)
{
  return x > INT_MIN ? x - 1 : x;
}

CERASTES_PURE bool all_set(int i, unop_fn **t, int n)
{
  return !(0 <= i && i < n) || t[i] != NULL;
}

int use(int i, int x)
    CERASTES_REQUIRES(0 <= i && i < 3)
{
  unop_fn *t[3];
  t[0] = inc;
  t[1] = dec;
  t[2] = NULL;
  CERASTES_CHECK(cerastes_forall(all_set, t, 3));  // <- here
  return t[i] != NULL;
}
