#include "common.h"
void bad(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n) && cerastes_forall(kept_y, p, n))
{
  CERASTES_INVARIANT(0 <= n && n <= cerastes_old(n) && cerastes_forall(kept_y, p, n))
  CERASTES_DECREASES(n)
  while (0 < n) { n = n - 1; p[n].y = 0; }
}
