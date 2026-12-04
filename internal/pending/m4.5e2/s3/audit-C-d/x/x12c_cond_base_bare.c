// audit C-d item 1 (X1); expected: ctl
#include <cerastes.h>
CERASTES_PURE bool gc(int i, const int *a, const int *b, int n) { return !(0 <= i && i < n) || a[i] >= (n > 0 ? a : b)[0]; }
CERASTES_PURE int mc(const int *a, const int *b, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, n) && 1 <= n && cerastes_forall(gc, a, b, n)) { return a[0]; }
int f(const int *p, const int *q, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && cerastes_reads_range(q, n) && 3 <= n && cerastes_forall(gc, p, q, n) && mc(p, q, n) >= p[0]) CERASTES_ENSURES(r, cerastes_reads_range(p, n) && cerastes_reads_range(q, n)) { (void)p; (void)q; (void)n; return 0; }
