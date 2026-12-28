#include "common.h"
CERASTES_PURE bool same_as(int k, const struct P *p, const struct P *q, int m)
{
  return !(0 <= k && k < m) || p[k].y == cerastes_old(q[k].y);
}
// q's entry value; p is another block: claim p[k].y == old(q[k].y) with no such requires: must fail at entry
void f(struct P *p, struct P *q, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && cerastes_owns_range(q, n) && 1 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n) && cerastes_owns_range(q, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(same_as, p, q, n))
  CERASTES_DECREASES(n - i)
  while (i < n) { p[i].x = 0; i = i + 1; }
}
