#include <cerastes.h>
#include <stddef.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
int f(int *p, int n) CERASTES_REQUIRES(n > 3 && cerastes_owns_range(p, n)) { int *q = p;
 CERASTES_CHECK(cerastes_forall(nonneg, q + (n - 2), 1));
 return q[0]; }
