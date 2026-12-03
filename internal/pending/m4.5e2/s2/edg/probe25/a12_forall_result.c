#include <cerastes.h>
#include <stddef.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
const int *f(const int *p, int n) CERASTES_REQUIRES(n > 3 && cerastes_reads_range(p, n)) CERASTES_ENSURES(r, cerastes_forall(nonneg, r + 1, 1)) { return p; }
