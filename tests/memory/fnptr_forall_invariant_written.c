// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: R6 O1: an invariant quantifies over a table whose elements all have a value
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int unop_fn(int);

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

CERASTES_PURE bool all_set(int i, unop_fn **a, int n)
{
  return !(0 <= i && i < n) || a[i] != NULL;
}

int use(void)
{
  unop_fn *t[2] = {inc, inc};
  int i = 0;
  int set = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && cerastes_forall(all_set, t, 2))
  CERASTES_DECREASES(2 - i)
  while (i < 2)
  {
    t[i] = inc;
    set = t[i] != NULL;
    i++;
  }
  return set;
}
