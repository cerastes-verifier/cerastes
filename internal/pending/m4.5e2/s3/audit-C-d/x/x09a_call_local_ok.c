// audit C-d item 1 (X1); expected: V
#include <cerastes.h>
CERASTES_PURE bool ge_first(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= a[0]; }
CERASTES_PURE int minfirst(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(ge_first, a, n)) { return a[0]; }
int g(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(ge_first, a, n)) CERASTES_ENSURES(r, cerastes_reads_range(a, n) && r == a[0]) { (void)n; return a[0]; }
int gm(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(ge_first, a, n) && minfirst(a, n) >= 0) CERASTES_ENSURES(r, cerastes_reads_range(a, n) && r == minfirst(a, n)) { (void)n; return a[0]; }
int c1(void) { int a[4] = {9, 1, 2, 3}; int r = g(a + 1, 3); CERASTES_CHECK(r == 1); return r; }
int c2(void) { int a[4] = {9, 1, 2, 3}; int r = g(&a[1], 3); CERASTES_CHECK(r == 1); return r; }
