// audit C-d item 1 (X1); expected: R?
#include <cerastes.h>
CERASTES_PURE bool first_nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[0] >= 0; }
CERASTES_PURE int pfn(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(first_nonneg, a, n)) { return a[0]; }
int f(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && p[1] >= 0 && pfn(p + 1, n - 1) >= 0) CERASTES_ENSURES(r, cerastes_reads_range(p, n)) { (void)p; (void)n; return 0; }
