#include "common.h"
// right twin of the sibling: two different parameters, current over p, entry over q, writes through p only of a sibling
CERASTES_PURE bool prefix(int k, const struct P *p, const struct P *q, int i, int m)
{
  return !(0 <= k && k < m) || p[k].y == (k < i ? cerastes_old(q[k].x) : cerastes_old(p[k].y));
}
CERASTES_PURE bool kq(int k, const struct P *q, int m)
{
  return !(0 <= k && k < m) || q[k].x == cerastes_old(q[k].x);
}
void good(struct P *p, struct P *q, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && cerastes_owns_range(q, n) && 1 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n) && cerastes_owns_range(q, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(kq, q, n) && cerastes_forall(prefix, p, q, i, n))
  CERASTES_DECREASES(n - i)
  while (i < n) { p[i].y = q[i].x; i = i + 1; }
}
