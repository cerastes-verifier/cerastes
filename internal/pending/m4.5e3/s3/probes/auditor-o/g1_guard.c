#include "common.h"
CERASTES_PURE bool old_zero(int k, const struct P *p, int m)
{
  return !(0 <= k && k < m) || cerastes_old(p[k].y) == 0;
}
void acquire(struct P *p, bool c, int n)
    CERASTES_REQUIRES((c ? cerastes_owns_range(p, n) : true) && 1 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n));
// owned at entry only if c
void f(struct P *p, bool c, int n)
    CERASTES_REQUIRES((c ? cerastes_owns_range(p, n) : true) && 1 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  acquire(p, c, n);
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && (c || cerastes_forall(old_zero, p, n)))
  CERASTES_DECREASES(n - i)
  while (i < n) { p[i].x = 0; i = i + 1; }
}
