#include "common.h"
static struct P g[4];
CERASTES_PURE bool kg(int k, const struct P *p)
{
  return !(0 <= k && k < 4) || p[k].y == cerastes_old(p[k].y);
}
void f(void)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(cerastes_owns(g))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4 && cerastes_forall(kg, g))
  CERASTES_DECREASES(4 - i)
  while (i < 4) { g[i].y = 0; i = i + 1; }
}
