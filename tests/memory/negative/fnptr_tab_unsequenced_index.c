// expect: error unsequenced @ L34
// mode: c23, c++20
// twin: tests/memory/fnptr_tab_sequenced_result.c
// Pins: S4: the callee and the argument are unsequenced: `t[g](setg())`
// From Audit R's probes (M4.7 session 5, S2 to S4)
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

static int inc(int x)
    CERASTES_REQUIRES(x < INT_MAX)
    CERASTES_ENSURES(r, r == x + 1)
{
  return x + 1;
}

typedef int inc_fn(int x)
    CERASTES_REQUIRES(x < INT_MAX)
    CERASTES_ENSURES(r, r == x + 1);

static int g = 0;

static int setg(void)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(r, cerastes_owns(g) && r == 0 && g == 1)
{
  g = 1;
  return 0;
}

int main(void)
{
  inc_fn *t[2] = {inc, NULL};
  return t[g](setg());  // <- here
}
