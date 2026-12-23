// expect: error function-type:postcondition @ L33
// mode: c23
// twin: tests/memory/fnptr_tab_compound_literal_contract.c
// Pins: D2: `twice` does not satisfy the type at its element of the literal (pre-registered before Part R's code)
// c-only: C++ has no compound literals (the front end refuses the extension)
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

int use(int i, int x)
    CERASTES_REQUIRES(0 <= i && i < 2 && 0 <= x && x < 100)
    CERASTES_ENSURES(r, 0 <= r && r <= 100)
{
  step_fn **p = (step_fn *[2]){up,
                               twice};  // <- here
  return p[i](x);
}
