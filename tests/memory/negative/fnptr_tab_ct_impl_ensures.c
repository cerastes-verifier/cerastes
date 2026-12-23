// expect: error function-type:postcondition @ L39
// mode: c23, c++20
// twin: tests/memory/fnptr_tab_ct_call.c
// Pins: R3: a wrong function in the table, reported at its element's line
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int step_fn(int x)
    CERASTES_REQUIRES(0 <= x && x < 100)
    CERASTES_ENSURES(r, 0 <= r && r <= 100);

static int up(int x)
    CERASTES_REQUIRES(0 <= x && x < 100)
    CERASTES_ENSURES(r, r == x + 1)
{
  return x + 1;
}

static int twice(int x)
    CERASTES_REQUIRES(0 <= x && x < 100)
    CERASTES_ENSURES(r, r == 2 * x)
{
  return 2 * x;
}

static int zero(int x)
    CERASTES_ENSURES(r, r == 0)
{
  (void)x;
  return 0;
}

int use(int i, int x)
    CERASTES_REQUIRES(0 <= i && i < 3 && 0 <= x && x < 100)
{
  step_fn *t[3] = {up,
                   twice,  // <- here
                   zero};
  return t[i](x);
}
