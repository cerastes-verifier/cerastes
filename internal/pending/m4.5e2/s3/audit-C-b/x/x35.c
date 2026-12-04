#include <cerastes.h>
void scr(int *p, int k, int n) CERASTES_REQUIRES(cerastes_owns_range(p + k, n) && 0 <= k && k <= 100 && 1 <= n && n <= 100) CERASTES_ENSURES(cerastes_owns_range(p + k, n));
CERASTES_PURE bool lt100(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] < 100; }
int f(int *p, int c, int n) CERASTES_REQUIRES((c ? cerastes_owns_range(p + 1, n) : 1) && 1 <= n && n <= 100) CERASTES_ENSURES(r, (c ? cerastes_owns_range(p + 1, n) : 1)) { int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n) CERASTES_DECREASES(n - i) while (i < n) { if (c) { p[1 + i] = 0; } i++; } return 0; }
int w(int *p, int c, int n) CERASTES_REQUIRES((c ? cerastes_owns_range(p + 1, n) : 1) && 1 <= n && n <= 100) CERASTES_ENSURES(r, (c ? cerastes_owns_range(p + 1, n) : 1)) { int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n) CERASTES_DECREASES(n - i) while (i < n) { if (c) { p[i] = 0; } i++; } return 0; } /* W L7 */
