// audit C-d item 1 (X1); expected: V then F L8
#include <cerastes.h>
CERASTES_PURE bool ge_b0(int i, const int *a, const int *b, int n) { return !(0 <= i && i < n) || a[i] >= b[0]; }
CERASTES_PURE int m2(const int *a, const int *b, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, n) && 1 <= n && cerastes_forall(ge_b0, a, b, n)) { return a[0]; }
CERASTES_PURE bool ge5(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 5; }
int f(const int *p, const int *q, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && cerastes_reads_range(q, n) && 3 <= n && n <= 4 && q[0] <= 5 && cerastes_forall(ge5, p, n) && m2(p + 1, q, n - 1) >= 5) CERASTES_ENSURES(r, cerastes_reads_range(p, n) && cerastes_reads_range(q, n) && r == m2(p + 1, q, n - 1)) { (void)n; (void)q; return p[1]; }
int ok(void) { int a[4] = {5, 6, 7, 8}; int b[4] = {5, 0, 0, 0}; int r = f(a, b, 4); CERASTES_CHECK(r == 6); return r; }
int bad(void) { int a[4] = {5, 6, 7, 8}; int b[4] = {5, 0, 0, 0}; int r = f(a, b, 4); CERASTES_CHECK(r == 5); /*W*/ return r; }
