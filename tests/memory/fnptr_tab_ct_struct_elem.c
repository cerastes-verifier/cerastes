// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: R3: the callback members of an array of structures are conversion sites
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

struct cmd
{
  int id;
  step_fn *run;
};

int use(int i, int x)
    CERASTES_REQUIRES(0 <= i && i < 2 && 0 <= x && x < 100)
    CERASTES_ENSURES(r, 0 <= r && r <= 100)
{
  struct cmd c[2] = {{1, up}, {2, zero}};
  return c[i].run(x);
}
