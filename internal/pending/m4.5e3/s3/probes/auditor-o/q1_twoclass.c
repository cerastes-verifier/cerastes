#include "common.h"
CERASTES_PURE bool two(int k, const struct P *p, int m)
{
  return !(0 <= k && k + 1 < m) || (p[k].y == cerastes_old(p[k].y) && p[k + 1].x == p[k + 1].x);
}
void good(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n && n < 1000)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(two, p, n))
  CERASTES_DECREASES(n - i)
  while (i < n) { p[i].x = 0; i = i + 1; }
}
