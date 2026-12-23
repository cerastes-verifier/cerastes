// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: S4: the callee taken before the argument, or the argument before the callee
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

static int setg(void)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(r, cerastes_owns(g) && r == 0 && g == 1)
{
  g = 1;
  return 0;
}

int main(void)
{
  inc_fn *p = pick();
  int a = p(g);
  inc_fn *t[2] = {inc, NULL};
  int i = g - 5;
  int k = setg();
  int b = t[i](k);
  CERASTES_CHECK(a == 6 && b == 1);
  return a + b;
}
