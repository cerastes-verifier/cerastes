// expect: error uninitialized @ L26
// mode: c23, c++20
// twin: tests/memory/fnptr_forall_check.c
// Pins: R2 R6 advisor (d): a `check` quantifies over an element nothing wrote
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

int use(void)
{
  unop_fn *t[2];
  t[0] = inc;
  CERASTES_CHECK(cerastes_forall(all_set, t, 2));  // <- here
  return t[0] != NULL;
}
