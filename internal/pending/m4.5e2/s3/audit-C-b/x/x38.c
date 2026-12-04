#include <cerastes.h>
void scr(int *p, int k, int n) CERASTES_REQUIRES(cerastes_owns_range(p + k, n) && 0 <= k && k <= 100 && 1 <= n && n <= 100) CERASTES_ENSURES(cerastes_owns_range(p + k, n));
CERASTES_PURE bool lt100(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] < 100; }
int z(int *p, int *q, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && cerastes_owns(*q) && 2 <= n && n <= 100 && *q == 5 && p[0] == 4 && p[n - 1] == 3)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && cerastes_owns(*q))
{ int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n) CERASTES_DECREASES(n - i) while (i < n) { *q = i; i++; }
  CERASTES_CHECK(p[0] == 4 && p[n - 1] == 3); /* the zero-offset control of c7b L30 */
  return 0; }
