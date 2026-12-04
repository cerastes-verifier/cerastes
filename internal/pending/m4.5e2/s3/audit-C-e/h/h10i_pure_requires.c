// audit C-e: in a pure function requires; L5
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int mn(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n)) { return a[0]; }
CERASTES_PURE int w(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 3 <= n && cerastes_forall(nonneg, a, n) && mn(a + 1, 2) >= 0) { return a[0]; }
int f(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && cerastes_forall(nonneg, p, n) && w(p, n) >= 0) CERASTES_ENSURES(r, cerastes_reads_range(p, n)) { (void)p; (void)n; return 0; }
