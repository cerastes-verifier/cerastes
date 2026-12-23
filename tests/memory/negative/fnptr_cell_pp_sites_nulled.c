// expect: error check @ L25
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_pp_sites.c
// Pins: record 0076 item 9: a null stored through `K ***` reaches the cell two loads down
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int first_fn(int x)
    CERASTES_ENSURES(r, r >= 0);

static int zero(int x)
    CERASTES_ENSURES(r, r >= 0)
{
  return x * 0;
}

int use(void)
{
  first_fn *q = zero;
  first_fn **b = &q;
  first_fn ***t = &b;
  **t = NULL;
  CERASTES_CHECK(q != NULL);  // <- here
  return q == NULL;
}
