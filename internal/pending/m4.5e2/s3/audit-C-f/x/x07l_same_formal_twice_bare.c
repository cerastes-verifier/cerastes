// audit C-d item 1 (X1); expected: ctl
#include <cerastes.h>
CERASTES_PURE bool ge_b0(int i, const int *a, const int *b, int n) { return !(0 <= i && i < n) || a[i] >= b[0]; }
CERASTES_PURE int m1(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(ge_b0, a, a, n)) { return a[0]; }
int f(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && cerastes_forall(ge_b0, p, p, n) && m1(p, n) >= p[0]) CERASTES_ENSURES(r, cerastes_reads_range(p, n)) { (void)p; (void)n; return 0; }
