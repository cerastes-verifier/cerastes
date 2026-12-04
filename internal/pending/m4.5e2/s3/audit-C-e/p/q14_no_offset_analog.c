// audit C-e addendum: the no-offset analog (q == p), a caller that passes the array twice: the form the base has
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int mn(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n)) { return a[0]; }
int f(const int *p, const int *q, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && cerastes_reads_range(q, n) && 3 <= n && n <= 4 && cerastes_forall(nonneg, p, n) && q == p && mn(q, n) >= 0) CERASTES_ENSURES(r, cerastes_reads_range(p, n) && cerastes_reads_range(q, n)) { (void)p; (void)q; (void)n; return 0; }
int caller(void) { int a[4] = {1, 2, 3, 4}; return f(a, a, 4) + a[0]; }
