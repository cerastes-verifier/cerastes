#include "h.h"
struct N { struct N *next; int v; };
CERASTES_PURE bool next_null(int k, const struct N *p, int m) { return !(0 <= k && k < m) || p[k].next == NULL; }
void g(struct N *p, int n) CERASTES_REQUIRES(0 <= n && n < 100 && cerastes_owns_range(p, n) && cerastes_forall(next_null, p, n)) CERASTES_ENSURES(cerastes_owns_range(p, n) && cerastes_forall(next_null, p, n))
{ int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(next_null, p, n))
  CERASTES_DECREASES(n - i)
  while (i < n) { if (i == 2) { p[i].next = p; } i = i + 1; } }
