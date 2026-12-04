// audit C-d item 1 (X1); expected: F L6 L7
#include <cerastes.h>
CERASTES_PURE bool ge_b0(int i, const int *a, const int *b, int n) { return !(0 <= i && i < n) || a[i] >= b[0]; }
CERASTES_PURE int m2(const int *a, const int *b, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, n) && 1 <= n && cerastes_forall(ge_b0, a, b, n)) { return a[0]; }
CERASTES_PURE bool ge5(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 5; }
int f(const int *p, const int *q, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && cerastes_reads_range(q, n) && 3 <= n && cerastes_forall(ge5, p, n) && q[0] == 6 && m2(p + 1, q, n - 1) >= 5) /*W: p[i + 1] >= 6 is not known*/ CERASTES_ENSURES(r, cerastes_reads_range(p, n) && cerastes_reads_range(q, n)) { (void)p; (void)q; (void)n; return 0; }
int g(const int *p, const int *q, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && cerastes_reads_range(q, n) && 3 <= n && cerastes_forall(ge5, p, n) && q[0] == 5 && m2(p + 1, q, n) >= 5) /*W: one element past the range of p*/ CERASTES_ENSURES(r, cerastes_reads_range(p, n) && cerastes_reads_range(q, n)) { (void)p; (void)q; (void)n; return 0; }
