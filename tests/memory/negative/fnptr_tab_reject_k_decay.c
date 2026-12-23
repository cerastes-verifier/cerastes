// expect: rejected cerastes-unsupported_expression @ L31
// mode: c23, c++20
// twin: tests/memory/fnptr_tab_k_same.c
// Pins: R3: `K1 *t[n]` decays to a `K2 **` without a word from the front end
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

static int take(other_fn **p)
{
  return p != NULL;
}

int use(void)
{
  low_fn *t[2] = {one, one};
  return take(t);  // <- here
}
