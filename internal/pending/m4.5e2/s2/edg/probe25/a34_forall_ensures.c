#include <cerastes.h>
#include <stddef.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
void f(int *p, int n) CERASTES_REQUIRES(n > 3 && cerastes_owns_range(p, n)) CERASTES_ENSURES(cerastes_owns_range(p, n) && cerastes_forall(nonneg, p + 1, n - 1)) { (void)p; }
