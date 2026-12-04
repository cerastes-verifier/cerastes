// audit C-d item 1 (X1); expected: ?
#include <cerastes.h>
CERASTES_PURE bool same0(int i, int *const *a, int n) { return !(0 <= i && i < n) || a[i] == a[0]; }
CERASTES_PURE int cntp(int *const *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(same0, a, n)) { return n; }
int f(int *const *pp, int n) CERASTES_REQUIRES(cerastes_reads_range(pp, n) && 3 <= n && cerastes_forall(same0, pp, n) && cntp(pp + 1, n - 1) >= 0) CERASTES_ENSURES(r, cerastes_reads_range(pp, n)) { (void)pp; (void)n; return 0; }
