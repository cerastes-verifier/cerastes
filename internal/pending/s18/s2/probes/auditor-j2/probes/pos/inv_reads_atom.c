#include "../mk.h"
int f(int have, int k, struct P *p, int m)
    CERASTES_REQUIRES(cerastes_owns_range(p, m) && 0 <= m && cerastes_forall(x_zero, p, m))
    CERASTES_ENSURES(r, cerastes_owns_range(p, m))
{
  MAKE;
  int v = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= m && cerastes_forall(x_zero, p, m) && cerastes_reads(n->value))
  CERASTES_DECREASES(m - i)
  while (i < m) {
    v = n->value;
    i = i + 1;
  }

  STEP;
  DROP;
  return v;
}
