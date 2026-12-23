// expect: rejected cerastes-unsupported_expression @ L27
// mode: c23, c++20
// twin: tests/memory/fnptr_tab_k_same.c
// Pins: R3: a value of another contract type stored into a table
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int low_fn(int x)
    CERASTES_ENSURES(r, r >= 0);

typedef int other_fn(int x)
    CERASTES_ENSURES(r, r >= 0);

static int one(int x)
    CERASTES_ENSURES(r, r == 1)
{
  (void)x;
  return 1;
}

int use(void)
{
  low_fn *t[1] = {one};
  other_fn *o = one;
  t[0] = o;  // <- here
  return t[0] != NULL;
}
