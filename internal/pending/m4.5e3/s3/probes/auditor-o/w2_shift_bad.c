#include "common.h"
CERASTES_PURE bool shifted(int k, const struct P *p, int lo, int m)
{
  return !(lo <= k && k < m - 1) || p[k + 1].y == cerastes_old(p[k].y);
}
// from the bottom: p[0].y goes everywhere
void bad(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 <= n && n < 1000)
    CERASTES_ENSURES(cerastes_owns_range(p, n) && cerastes_forall(shifted, p, 0, n))
{
  int i = 1;
  CERASTES_INVARIANT(1 <= i && i <= n && cerastes_forall(shifted, p, 0, i))
  CERASTES_DECREASES(n - i)
  while (i < n) { p[i].y = p[i - 1].y; i = i + 1; }
}
