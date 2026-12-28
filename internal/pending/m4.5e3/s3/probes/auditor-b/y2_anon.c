#include <cerastes.h>
#include <stddef.h>
struct O { struct { int x; int y; }; int z; };
CERASTES_PURE bool x_nonneg(int k, const struct O *p, int m) { return !(0 <= k && k < m) || p[k].x >= 0; }
void g(struct O *p, int n) CERASTES_REQUIRES(0 <= n && n < 100 && cerastes_owns_range(p, n) && cerastes_forall(x_nonneg, p, n)) CERASTES_ENSURES(cerastes_owns_range(p, n) && cerastes_forall(x_nonneg, p, n))
{ int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(x_nonneg, p, n))
  CERASTES_DECREASES(n - i)
  while (i < n) { p[i].x = -1; i = i + 1; } }
