// audit C-d item 1 (X1); expected: R
#include <cerastes.h>
CERASTES_PURE bool ge_first(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= a[0]; }
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int mo(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n) CERASTES_REQUIRES(cerastes_forall(nonneg, a, n)) CERASTES_REQUIRES(cerastes_forall(ge_first, a, n)) { return a[0]; }
int f(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && cerastes_forall(ge_first, p, n) && cerastes_forall(nonneg, p, n) && mo(p + 1, n - 1) >= 0) CERASTES_ENSURES(r, cerastes_reads_range(p, n)) { (void)p; (void)n; return 0; }
