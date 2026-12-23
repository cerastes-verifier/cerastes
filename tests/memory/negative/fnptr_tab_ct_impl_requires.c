// expect: error function-type:precondition @ L32
// mode: c23, c++20
// twin: tests/memory/fnptr_tab_ct_call.c
// Pins: R3: an implementer that requires more than the type, reported at its element's line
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

static int positive(int x)
    CERASTES_REQUIRES(0 < x && x < 100)
    CERASTES_ENSURES(r, r == x)
{
  return x;
}

int use(int i, int x)
    CERASTES_REQUIRES(0 <= i && i < 2 && 0 <= x && x < 100)
{
  step_fn *t[2] = {up,
                   positive};  // <- here
  return t[i](x);
}
