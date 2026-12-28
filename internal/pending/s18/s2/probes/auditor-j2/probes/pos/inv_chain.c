#include "../mk.h"
int f(int have, int k, struct P *p, int m)
    CERASTES_REQUIRES(cerastes_owns_range(p, m) && 0 <= m && cerastes_forall(x_zero, p, m))
    CERASTES_ENSURES(r, cerastes_owns_range(p, m))
{
  MAKE;
  int v = 0;
  if (!have) { n->next = NULL; }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= m && cerastes_forall(x_zero, p, m) && (!have || n->next->value == 5))
  CERASTES_DECREASES(m - i)
  while (i < m) {
    p[i].x = 0;
    i = i + 1;
  }

  STEP;
  DROP;
  return v;
}
