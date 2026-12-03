#include <cerastes.h>

CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
int f(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 1 && cerastes_forall(nonneg, p + 1, n - 1)) CERASTES_ENSURES(r, cerastes_owns_range(p, n)) { return 0; }
