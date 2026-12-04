// audit C-d item 1 (X1); expected: ?
#include <cerastes.h>
CERASTES_PURE bool ge_first(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= a[0]; }
CERASTES_PURE int mnc(int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(ge_first, (const int *)a, n)) { return a[0]; }
int f(int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && cerastes_forall(ge_first, (const int *)p, n) && mnc(p + 1, n - 1) >= 0) CERASTES_ENSURES(r, cerastes_reads_range(p, n)) { (void)p; (void)n; return 0; }
