#include "mk.h"
// range parameter in the contract, lists local; the read under the flag before the loop, a written step, the loop, a written step behind
int before(int have, struct P *p, int m)
    CERASTES_REQUIRES(cerastes_owns_range(p, m) && 0 <= m)
    CERASTES_ENSURES(r, cerastes_owns_range(p, m) && cerastes_forall(x_zero, p, m))
{
  MAKE;
  int v = have && n->next->value > 0;
  STEP;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= m && cerastes_forall(x_zero, p, i))
  CERASTES_DECREASES(m - i)
  while (i < m) {
    p[i].x = 0;
    i = i + 1;
  }
  v = have && n->next->value > 0;
  STEP;
  CERASTES_CHECK(cerastes_forall(x_zero, p, m) && (!have || n->next->value <= 2147483647));
  STEP;
  DROP;
  return v;
}
