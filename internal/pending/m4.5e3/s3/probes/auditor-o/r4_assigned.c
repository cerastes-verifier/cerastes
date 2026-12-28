#include "common.h"
void in_for(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 <= n)
    CERASTES_ENSURES(true)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(kept_y, p, n - i))
  CERASTES_DECREASES(n - i)
  for (; i < n; i = i + 1, p = p + 1) { p->x = 0; }
}
