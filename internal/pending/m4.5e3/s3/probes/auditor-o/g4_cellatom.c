#include "common.h"
// cell atom for element 0 + offset range: entry value of 0 is held by a cell only (documented false alarm: permission)
void f(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_owns_range(p + 1, n - 1) && 1 < n)
    CERASTES_ENSURES(cerastes_owns_range(p + 1, n - 1) && cerastes_owns(*p))
{
  int i = 1;
  CERASTES_INVARIANT(1 <= i && i <= n && cerastes_forall(kept_y, p, n))
  CERASTES_DECREASES(n - i)
  while (i < n) { p[i].x = 0; i = i + 1; }
}
