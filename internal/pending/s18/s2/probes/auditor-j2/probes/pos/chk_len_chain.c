#include "../mk.h"
int f(int have, int k, struct P *p, int m)
    CERASTES_REQUIRES(cerastes_owns_range(p, m) && 0 <= m && cerastes_forall(x_zero, p, m))
    CERASTES_ENSURES(r, cerastes_owns_range(p, m))
{
  MAKE;
  int v = 0;
  if (have) { n->next->value = 0; CERASTES_CHECK(cerastes_forall(x_zero, p, n->next->value)); }
  STEP;
  DROP;
  return v;
}
