#include "common.h"
void f(struct P *p, bool c, int n)
    CERASTES_REQUIRES((c ? cerastes_owns_range(p, n) : true) && 1 <= n)
    CERASTES_ENSURES((c ? cerastes_owns_range(p, n) : true) && (!c || cerastes_forall(kept_y, p, n)))
{
  if (!c) { return; }
  int i = 0;
  CERASTES_INVARIANT(c && 0 <= i && i <= n && cerastes_forall(kept_y, p, n))
  CERASTES_DECREASES(n - i)
  while (i < n) { p[i].x = 0; i = i + 1; }
}
