#include "common.h"
#define p2 (p)
#define MOVE(a, b) ((a) = (b))
void mac(struct P *p, struct P *q, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && cerastes_owns_range(q, n) && 1 <= n)
    CERASTES_ENSURES(true)
{
  MOVE(p2, q);
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(kept_y, p2, n))
  CERASTES_DECREASES(n - i)
  while (i < n) { p[i].x = 0; i = i + 1; }
}
