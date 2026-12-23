// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: R3: a store of a designator into a table is a conversion site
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
  step_fn *t[2] = {up, up};
  t[1] = zero;
  return t[i](x);
}
