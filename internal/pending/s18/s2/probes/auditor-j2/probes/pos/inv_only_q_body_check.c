#include "../mk.h"
int f(int have, int k, struct P *p, int m)
    CERASTES_REQUIRES(cerastes_owns_range(p, m) && 0 <= m && cerastes_forall(x_zero, p, m))
    CERASTES_ENSURES(r, cerastes_owns_range(p, m))
{
  MAKE;
  int v = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= m && cerastes_forall(x_zero, p, m))
  CERASTES_DECREASES(m - i)
  while (i < m) {
    CERASTES_CHECK((!have || n->next->value == 5) && cerastes_forall(x_zero, p, m));
    i = i + 1;
  }

  STEP;
  DROP;
  return v;
}
