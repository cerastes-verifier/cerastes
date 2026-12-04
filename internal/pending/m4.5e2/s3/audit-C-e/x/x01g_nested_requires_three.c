// audit C-d item 1 (X1); expected: ?
#include <cerastes.h>
CERASTES_PURE bool ge_first(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= a[0]; }
CERASTES_PURE int minfirst(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(ge_first, a, n)) { return a[0]; }
CERASTES_PURE int h4(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(ge_first, a, n) && minfirst(a, n) >= 0) { return a[0]; }
CERASTES_PURE int h5(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && n == 1 && a[0] >= 0 && h4(a, n) >= 0) { return a[0]; }
int f(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && p[1] >= 0 && h5(p + 1, 1) >= 0) CERASTES_ENSURES(r, cerastes_reads_range(p, n)) { (void)p; (void)n; return 0; }
