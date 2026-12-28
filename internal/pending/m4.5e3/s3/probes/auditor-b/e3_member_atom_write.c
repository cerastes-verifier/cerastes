#include "h.h"
struct T { int a; int b; };
struct O { struct T t; struct T u; };
CERASTES_PURE bool ta_zero(int k, const struct O *p, int m) { return !(0 <= k && k < m) || p[k].t.a == 0; }
void g(struct O *p, struct O *q, int n)
    CERASTES_REQUIRES(1 <= n && n < 100 && q == p && cerastes_owns(q->t) && cerastes_owns_range(p + 1, n - 1) && cerastes_forall(ta_zero, p, n))
    CERASTES_ENSURES(cerastes_owns(q->t) && cerastes_owns_range(p + 1, n - 1) && cerastes_forall(ta_zero, p, n))
{ int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(ta_zero, p, n))
  CERASTES_DECREASES(n - i)
  while (i < n) { struct T z = {7, 7}; q->t = z; i = i + 1; } }
