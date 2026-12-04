// audit C-e addendum: c_array called with a parameter
#include <cerastes.h>
CERASTES_PURE bool same_or_nn(int i, const int *a, const int *b, int n) { return !(0 <= i && i < n) || a == b || a[i] >= 0; }
CERASTES_PURE int pf(const int *a, const int *b, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(same_or_nn, a, b, n)) { return a[0]; }
int g(const int *q, int n) CERASTES_REQUIRES(cerastes_reads_range(q, n) && 1 <= n && pf(q, q, n) >= -5) CERASTES_ENSURES(r, cerastes_reads_range(q, n)) { (void)q; (void)n; return 0; }
int caller(const int *p) CERASTES_REQUIRES(cerastes_reads_range(p, 3)) CERASTES_ENSURES(r, cerastes_reads_range(p, 3)) { return g(p, 3); }
