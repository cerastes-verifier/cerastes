// expect: error unsequenced @ L33
// mode: c23, c++20
// twin: tests/memory/fnptr_tab_sequenced_result.c
// Pins: S4: the callee and the argument are unsequenced: `pick()(g)`, where `pick` writes `g`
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

static inc_fn *pick(void)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(r, cerastes_owns(g) && r == inc && g == 5)
{
  g = 5;
  return inc;
}

int main(void)
{
  return pick()(g);  // <- here
}
