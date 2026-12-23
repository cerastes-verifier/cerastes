// expect: error uninitialized @ L26
// mode: c23, c++20
// twin: tests/memory/fnptr_forall_invariant_written.c
// Pins: R2 R6: an invariant quantifies over elements nothing wrote: they have no value, and nothing says they are set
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
  unop_fn *t[2];
  int i = 0;
  int set = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && cerastes_forall(all_set, t, 2))  // <- here
  CERASTES_DECREASES(2 - i)
  while (i < 2)
  {
    t[i] = inc;
    set = t[i] != NULL;
    i++;
  }
  return set;
}
