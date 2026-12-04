// audit C-e: the same in an ensures; expected F L6 only
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int mu(const int *a, const int *u, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n)) { return u == a ? a[0] : -1; }
int ok(const int *p, int n, int c) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && cerastes_forall(nonneg, p, n)) CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == mu(p, c ? p + 1 : p, n)) { (void)n; return c ? -1 : p[0]; }
int bad(const int *p, int n, int c) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && cerastes_forall(nonneg, p, n)) CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == mu(p, c ? p + 1 : p, n)) { (void)n; (void)c; return p[0]; /*W L6*/ }
