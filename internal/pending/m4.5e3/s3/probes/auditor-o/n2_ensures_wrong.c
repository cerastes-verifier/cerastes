#include "common.h"
// break out of the loop after a write of y: ensures must fail
void brk(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n) && cerastes_forall(kept_y, p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(kept_y, p, n))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (p[i].x == 3) { p[i].y = 1; break; }
    p[i].x = 0;
    i = i + 1;
  }
}
// return out of the loop
void ret(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n) && cerastes_forall(kept_y, p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(kept_y, p, n))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (p[i].x == 3) { p[0].y = 1; return; }
    p[i].x = 0;
    i = i + 1;
  }
}
