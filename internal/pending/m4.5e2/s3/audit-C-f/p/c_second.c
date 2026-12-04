#include <cerastes.h>
CERASTES_PURE bool same_or_nn(int i, const int *a, const int *b, int n) { return !(0 <= i && i < n) || a == b || a[i] >= 0; }
CERASTES_PURE int pf(const int *a, const int *b, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(same_or_nn, a, b, n)) { return a[0]; }
int f1(const int *p, const int *q, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && q == p + 1 && pf(q, q, n - 1) >= -5) CERASTES_ENSURES(r, cerastes_reads_range(p, n)) { (void)p; (void)q; (void)n; return 0; }
int caller(void) { int a[4] = {1, 2, 3, 4}; return f1(a, a + 1, 4) + a[0]; }
