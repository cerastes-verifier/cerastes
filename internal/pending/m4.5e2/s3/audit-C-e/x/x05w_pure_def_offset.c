// audit C-d item 1 (X1); expected: R(def)
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int tail(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 2 <= n && cerastes_forall(nonneg, a + 1, n - 1)) { return a[1]; }
int f(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 4 <= n && cerastes_forall(nonneg, p, n) && tail(p + 1, n - 1) >= 0) CERASTES_ENSURES(r, cerastes_reads_range(p, n)) { (void)p; (void)n; return 0; }
