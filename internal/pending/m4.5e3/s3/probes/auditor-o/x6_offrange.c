#include "common.h"
// the range starts at p + lo; lo is lowered by the body before the loop: the entry places keep the entry lo
CERASTES_PURE bool from(int k, const struct P *p, int lo, int m)
{
  return !(lo <= k && k < m) || cerastes_old(p[k].y) == p[k].y;
}
void bad(struct P *p, int lo, int n)
    CERASTES_REQUIRES(1 <= lo && lo < 100 && 1 <= n && n < 100 && cerastes_owns_range(p + lo, n))
    CERASTES_ENSURES(true)
{
  int i = 0;
  lo = lo - 1;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(from, p, lo, lo + n))
  CERASTES_DECREASES(n - i)
  while (i < n) { i = i + 1; }
}
