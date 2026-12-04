// audit C-e addendum: the indexed-only clause: mn(q, 1) with q[0] >= 0 and no written quantifier over q in g; a call with an array
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int mn(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n)) { return a[0]; }
int g(const int *q, int n) CERASTES_REQUIRES(cerastes_reads_range(q, n) && n == 1 && q[0] >= 0 && mn(q, n) >= 0) CERASTES_ENSURES(r, cerastes_reads_range(q, n)) { (void)q; (void)n; return 0; }
int caller(void) { int a[4] = {1, 2, 3, 4}; return g(a, 1) + a[0]; }
