// expect: error postcondition @ L20
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_pp.c
// Pins: record 0076 item 9: a write of null through `K **` is seen by the callee's `ensures`
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

static int reset(int (**pp)(int))
    CERASTES_REQUIRES(cerastes_owns(*pp))
    CERASTES_ENSURES(r, cerastes_owns(*pp) && *pp != NULL)
{
  *pp = NULL;
  return 0;  // <- here
}

int use(void)
{
  int (*p)(int) = inc;
  return reset(&p);
}
