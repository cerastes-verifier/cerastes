#include "common.h"
void f(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  struct P *q = p;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(kept_y, q, n - i))
  CERASTES_DECREASES(n - i)
  while (i < n) { q->x = 0; q = q + 1; i = i + 1; }
}
