#include "h.h"
struct T { int a; int b; };
struct O { struct T t; struct T u; };
struct W2 { struct T t; int z; };
CERASTES_PURE bool ta_small(int k, const struct O *p, int m) { return !(0 <= k && k < m) || p[k].t.a <= 2147483647; }
void g(struct O *p, struct W2 *q)
    CERASTES_REQUIRES(cerastes_owns(*q) && cerastes_owns_range(p + 1, 1))
    CERASTES_ENSURES(cerastes_owns(*q) && cerastes_owns_range(p + 1, 1))
{ (void)q;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && cerastes_forall(ta_small, p, 2))
  CERASTES_DECREASES(2 - i)
  while (i < 2) { i = i + 1; } }
