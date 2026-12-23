// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: R3: each element of a static initializer is a conversion site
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

static step_fn *gt[2] = {up, zero};

int main(void)
{
  int r = gt[1](3);
  CERASTES_CHECK(r >= 0 && gt[0] == up);
  return gt[0](3) == 4 && r == 0;
}
