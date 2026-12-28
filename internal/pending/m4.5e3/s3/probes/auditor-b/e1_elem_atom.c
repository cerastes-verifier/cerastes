#include "h.h"
void g(struct P *p, struct P *q)
    CERASTES_REQUIRES(q == p && cerastes_owns(q[1]) && cerastes_owns_range(p + 2, 1))
    CERASTES_ENSURES(cerastes_owns(q[1]) && cerastes_owns_range(p + 2, 1))
{ (void)q;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1 && cerastes_forall(x_small, p, 1))
  CERASTES_DECREASES(1 - i)
  while (i < 1) { i = i + 1; } }
