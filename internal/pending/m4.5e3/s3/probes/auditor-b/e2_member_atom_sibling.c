#include "h.h"
struct T { int a; int b; };
struct O { struct T t; struct T u; };
CERASTES_PURE bool ua_small(int k, const struct O *p, int m) { return !(0 <= k && k < m) || p[k].u.a <= 2147483647; }
void g(struct O *p, struct O *q, int n)
    CERASTES_REQUIRES(1 <= n && n < 100 && q == p && cerastes_owns(q->t) && cerastes_owns_range(p + 1, n - 1))
    CERASTES_ENSURES(cerastes_owns(q->t) && cerastes_owns_range(p + 1, n - 1))
{ (void)q;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(ua_small, p, n))
  CERASTES_DECREASES(n - i)
  while (i < n) { i = i + 1; } }
