// audit C-c A.2: a quantifier at an offset in a loop invariant. W-marked lines must fail
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE bool le2(int i, const int *a, const int *b, int n) { return !(0 <= i && i < n) || a[i] <= b[i]; }
int f(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && 3 <= n && n <= 100 && cerastes_forall(nonneg, p + 1, n - 1)) CERASTES_ENSURES(r, cerastes_owns_range(p, n))
{ int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(nonneg, p + 1, n - 1)) /*W*/
  CERASTES_DECREASES(n - i) while (i < n) { p[n - 1] = -1; i++; }
  return 0; }
