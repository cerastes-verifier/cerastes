#include "common.h"
void bad(struct P *p, int m)
    CERASTES_REQUIRES(cerastes_owns_range(p, m) && 0 <= m)
    CERASTES_ENSURES(cerastes_owns_range(p, m) && cerastes_forall(kept_y, p, m))
{
  int n = m;
  CERASTES_INVARIANT(0 <= n && n <= m && cerastes_forall(kept_y, p, n))
  CERASTES_DECREASES(n)
  while (0 < n) { n = n - 1; p[n].y = 0; }
}
