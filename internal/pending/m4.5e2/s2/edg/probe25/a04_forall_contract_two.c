#include <cerastes.h>
#include <stddef.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
int f(const int *p, int n) CERASTES_REQUIRES(n > 3 && cerastes_reads_range(p, n) && cerastes_forall(nonneg, p, n) && cerastes_forall(nonneg, p + 1, n - 1)) { return 0; }
