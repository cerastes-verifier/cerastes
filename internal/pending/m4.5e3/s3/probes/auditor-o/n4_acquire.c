#include "common.h"
// owned at entry: one element; the callee gives the whole range. The entry values of [1, n) are not framed at entry.
void acquire(struct P *p, int m, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, m) && 1 <= m && m <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n));
CERASTES_PURE bool old_zero(int k, const struct P *p, int m)
{
  return !(0 <= k && k < m) || cerastes_old(p[k].y) == 0;
}
void f(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, 1) && 1 < n && p[0].y == 0)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  acquire(p, 1, n);
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(old_zero, p, n))
  CERASTES_DECREASES(n - i)
  while (i < n) { p[i].x = 0; i = i + 1; }
}
