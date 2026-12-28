#include "common.h"
CERASTES_PURE bool ix(int k, const struct P *p, const struct P *q, int m)
{
  return !(0 <= k && k < m) || q[cerastes_old(p[k].x)].y == 0;
}
void f(struct P *p, struct P *q, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && cerastes_owns_range(q, n) && 0 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n) && cerastes_owns_range(q, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(ix, p, q, n))
  CERASTES_DECREASES(n - i)
  while (i < n) { p[i].x = 0; i = i + 1; }
}
