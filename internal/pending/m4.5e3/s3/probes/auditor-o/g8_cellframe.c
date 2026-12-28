#include "common.h"
CERASTES_PURE bool old_zero(int k, const struct P *p, int m)
{
  return !(0 <= k && k < m) || cerastes_old(p[k].y) == 0;
}
CERASTES_PURE bool all_zero(int k, const struct P *p, int m)
{
  return !(1 <= k && k < m) || p[k].y == 0;
}
// element 0 is held through the cell atom of q == p only
void f(struct P *p, struct P *q, int n)
    CERASTES_REQUIRES(cerastes_owns(*q) && cerastes_owns_range(p + 1, n - 1) && q == p && 1 < n && cerastes_forall(all_zero, p, n))
    CERASTES_ENSURES(cerastes_owns(*q) && cerastes_owns_range(p + 1, n - 1))
{
  int i = 1;
  CERASTES_INVARIANT(1 <= i && i <= n && cerastes_forall(old_zero, p, n))
  CERASTES_DECREASES(n - i)
  while (i < n) { p[i].x = 0; i = i + 1; }
}
