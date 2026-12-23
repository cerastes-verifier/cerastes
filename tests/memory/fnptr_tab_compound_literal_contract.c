// expect: verified
// expect: native-ok
// mode: c23
// Pins: D2 R3: each element of an array compound literal is a conversion site (pre-registered before Part R's code)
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

static int zero(int x)
    CERASTES_ENSURES(r, r == 0)
{
  (void)x;
  return 0;
}

int use(int i, int x)
    CERASTES_REQUIRES(0 <= i && i < 2 && 0 <= x && x < 100)
    CERASTES_ENSURES(r, 0 <= r && r <= 100)
{
  step_fn **p = (step_fn *[2]){up, zero};
  return p[i](x);
}
