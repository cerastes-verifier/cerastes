#include "common.h"
CERASTES_PURE bool shifted(int k, const struct P *p, int lo, int m)
{
  return !(lo <= k && k < m - 1) || p[k + 1].y == cerastes_old(p[k].y);
}
CERASTES_PURE bool upto(int k, const struct P *p, int i)
{
  return !(0 <= k && k <= i) || p[k].y == cerastes_old(p[k].y);
}
void good(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 <= n && n < 1000)
    CERASTES_ENSURES(cerastes_owns_range(p, n) && cerastes_forall(shifted, p, 0, n))
{
  int i = n - 1;
  CERASTES_INVARIANT(0 <= i && i <= n - 1 && cerastes_forall(upto, p, i) && cerastes_forall(shifted, p, i, n))
  CERASTES_DECREASES(i)
  while (0 < i) { p[i].y = p[i - 1].y; i = i - 1; }
}
