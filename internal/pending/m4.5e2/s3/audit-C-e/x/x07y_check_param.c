// audit C-d item 1 (X1); expected: exit 3?
#include <cerastes.h>
CERASTES_PURE bool ge_b0(int i, const int *a, const int *b, int n) { return !(0 <= i && i < n) || a[i] >= b[0]; }
CERASTES_PURE int m2(const int *a, const int *b, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, n) && 1 <= n && cerastes_forall(ge_b0, a, b, n)) { return a[0]; }
int f(const int *p, const int *q, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && cerastes_reads_range(q, n) && n == 3 && q[0] <= p[1] && q[0] <= p[2]) CERASTES_ENSURES(r, cerastes_reads_range(p, n) && cerastes_reads_range(q, n)) { CERASTES_CHECK(m2(p + 1, q, n - 1) == p[1]); return q[0]; }
