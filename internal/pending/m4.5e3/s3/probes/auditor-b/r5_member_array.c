#include "h.h"
struct A { int a[2]; int x; };
CERASTES_PURE bool f1(int k, const struct A *p, int m) { return !(0 <= k && k < m) || p[k].a[1] == 0; }
void g(struct A *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n) CERASTES_ENSURES(cerastes_owns_range(p, n))
{ int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(f1, p, i))
  CERASTES_DECREASES(n - i)
  while (i < n) { p[i].a[1] = 0; i = i + 1; } }
