#include "common.h"
// range with an offset: element 0 not held at entry; claimed over 0..n
void give0(struct P *p) CERASTES_REQUIRES(true) CERASTES_ENSURES(cerastes_owns(*p));
void f(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p + 1, n - 1) && 1 < n)
    CERASTES_ENSURES(cerastes_owns_range(p + 1, n - 1) && cerastes_owns(*p))
{
  give0(p);
  int i = 1;
  CERASTES_INVARIANT(1 <= i && i <= n && cerastes_forall(kept_y, p, n))
  CERASTES_DECREASES(n - i)
  while (i < n) { p[i].x = 0; i = i + 1; }
}
