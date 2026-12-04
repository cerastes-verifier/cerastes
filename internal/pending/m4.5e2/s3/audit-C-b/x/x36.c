#include <cerastes.h>
void scr(int *p, int k, int n) CERASTES_REQUIRES(cerastes_owns_range(p + k, n) && 0 <= k && k <= 100 && 1 <= n && n <= 100) CERASTES_ENSURES(cerastes_owns_range(p + k, n));
CERASTES_PURE bool lt100(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] < 100; }
int f(int *p, int k) CERASTES_REQUIRES(cerastes_owns(p[k]) && 0 <= k && k <= 100) CERASTES_ENSURES(r, cerastes_owns(p[k]) && p[k] == 5) { int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 5 && (i == 0 || p[k] == i)) CERASTES_DECREASES(5 - i) while (i < 5) { i++; p[k] = i; } return 0; }
int w(int *p, int k) CERASTES_REQUIRES(cerastes_owns(p[k]) && 0 <= k && k <= 100) CERASTES_ENSURES(r, cerastes_owns(p[k])) { int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 5) CERASTES_DECREASES(5 - i) while (i < 5) { i++; p[k + 1] = i; } return 0; } /* W L7 */
