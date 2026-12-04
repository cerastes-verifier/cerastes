// audit C-d item 1 (X1); expected: ?
#include <cerastes.h>
CERASTES_PURE int idn(const int *a, int n) { return n; }
CERASTES_PURE int h7(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && n == 1 && idn(a, n) >= 0) { return a[0]; }
int f(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && h7(p + 1, 1) >= 0) CERASTES_ENSURES(r, cerastes_reads_range(p, n)) { (void)p; (void)n; return 0; }
