#include "common.h"
void in_cond(struct P *p, struct P *q, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && cerastes_owns_range(q, n) && 1 <= n)
    CERASTES_ENSURES(true)
{
  if ((p = q) != NULL) { }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(kept_x, p, n))
  CERASTES_DECREASES(n - i)
  while (i < n) { p[i].y = 0; i = i + 1; }
}
