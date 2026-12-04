// audit C-d item 1 (X1); expected: ?
#include <cerastes.h>
CERASTES_PURE bool ge_firstl(int i, const long *a, int n) { return !(0 <= i && i < n) || a[i] >= a[0]; }
CERASTES_PURE long ml(const long long *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(ge_firstl, (const long *)a, n)) { return a[0]; }
long f(const long long *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && ml(p + 1, n - 1) >= 0) CERASTES_ENSURES(r, cerastes_reads_range(p, n)) { (void)p; (void)n; return 0; }
