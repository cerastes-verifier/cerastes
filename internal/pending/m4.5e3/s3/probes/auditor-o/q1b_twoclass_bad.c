#include "common.h"
CERASTES_PURE bool two(int k, const struct P *p, int m)
{
  return !(0 <= k && k < m - 1) || p[k + 1].y == cerastes_old(p[k].y);
}
void bad(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 2 <= n && n < 1000)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(two, p, n))
  CERASTES_DECREASES(n - i)
  while (i < n) { p[i].x = 0; i = i + 1; }
}
