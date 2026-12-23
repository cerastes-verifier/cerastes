// expect: error check @ L40
// mode: c23, c++20
// twin: tests/memory/fnptr_forall_fill_loop.c
// Pins: R2 R6 advisor (d): the loop proves only non-null: which function is not known
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int unop_fn(int);

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

CERASTES_PURE bool all_set(int i, unop_fn **t, int n)
{
  return !(0 <= i && i < n) || t[i] != NULL;
}

static void fill(unop_fn **t, int n)
    CERASTES_REQUIRES(cerastes_owns_range(t, n) && n >= 0)
    CERASTES_ENSURES(cerastes_owns_range(t, n) && cerastes_forall(all_set, t, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(all_set, t, i))
  CERASTES_DECREASES(n - i)
  while (i < n)
  {
    t[i] = inc;
    i++;
  }
}

int main(void)
{
  unop_fn *t[4] = {0};
  fill(t, 4);
  CERASTES_CHECK(t[0] == inc);  // <- here
  return t[2](1) == 2;
}
