#include <cerastes.h>
void scr(int *p, int k, int n) CERASTES_REQUIRES(cerastes_owns_range(p + k, n) && 0 <= k && k <= 100 && 1 <= n && n <= 100) CERASTES_ENSURES(cerastes_owns_range(p + k, n));
CERASTES_PURE bool lt100(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] < 100; }
int f(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p + 1, n) && 1 <= n && n <= 100) CERASTES_ENSURES(r, cerastes_owns_range(p + 1, n) && cerastes_forall(lt100, p, 0)) { int *q = p + 1; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(lt100, q, i)) CERASTES_DECREASES(n - i) while (i < n) { q[i] = 7; i++; } return 0; }
int w(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p + 1, n) && 1 <= n && n <= 100) CERASTES_ENSURES(r, cerastes_owns_range(p + 1, n)) { int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(lt100, p, i)) CERASTES_DECREASES(n - i) while (i < n) { p[1 + i] = 7; i++; } return 0; } /* W L7: at i == 1 the invariant reads p[0] */
