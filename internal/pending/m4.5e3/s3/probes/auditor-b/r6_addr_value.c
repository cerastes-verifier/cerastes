#include "h.h"
struct N { struct N *next; int v; };
CERASTES_PURE bool f1(int k, const struct N *p, int m) { return !(0 <= k && k + 1 < m) || p[k].next == &p[k + 1]; }
void g(struct N *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n) CERASTES_ENSURES(cerastes_owns_range(p, n))
{ int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(f1, p, i))
  CERASTES_DECREASES(n - i)
  while (i < n) { i = i + 1; } }
