// audit C-d item 1 (X1); expected: ?
#include <cerastes.h>
CERASTES_PURE bool triv(int i, const int *a, int n) { return !(0 <= i && i < n) || n > i; }
CERASTES_PURE int pt(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(triv, a, n)) { return a[0]; }
int f(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && pt(p + 1, n - 1) >= 0 || true) CERASTES_ENSURES(r, cerastes_reads_range(p, n)) { (void)p; (void)n; return 0; }
int g(void) { int a[4] = {9, 1, 2, 3}; CERASTES_CHECK(pt(a + 1, 3) == 1); return a[0]; }
