#include <cerastes.h>

CERASTES_PURE bool nonneg2(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
void f(int *p, int *q) CERASTES_REQUIRES(p <= q && cerastes_owns_range(p, 3) && cerastes_forall(nonneg2, p, (int)(q - p))) CERASTES_ENSURES(cerastes_owns_range(p, 3)) { (void)p; (void)q; }
