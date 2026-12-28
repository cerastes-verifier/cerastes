#include "common.h"
// must_init: y never initialized at entry; after a filling loop the second loop claims y kept since entry
void f(CERASTES_MUST_INIT struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(kept_y, p, i))
  CERASTES_DECREASES(n - i)
  while (i < n) { p[i].x = 0; p[i].y = 0; i = i + 1; }
}
