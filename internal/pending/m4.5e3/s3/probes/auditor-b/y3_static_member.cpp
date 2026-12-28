#include <cerastes.h>
#include <stddef.h>
struct Q { static int s; int x; };
int Q::s = 0;
CERASTES_PURE bool s_nonneg(int k, const Q *p, int m) { return !(0 <= k && k < m) || p[k].s >= 0; }
void g(Q *p, int n) CERASTES_REQUIRES(0 <= n && n < 100 && cerastes_owns_range(p, n)) CERASTES_ENSURES(cerastes_owns_range(p, n))
{ int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(s_nonneg, p, n))
  CERASTES_DECREASES(n - i)
  while (i < n) { Q::s = -1; i = i + 1; } }
