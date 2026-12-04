// audit C-e: a trailing argument of a written quantifier (contract); the application is at L6
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int mn(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n)) { return a[0]; }
CERASTES_PURE bool gek(int i, const int *a, int k, int n) { return !(0 <= i && i < n) || a[i] >= k; }
int f(const int *p, int n, int c) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && cerastes_forall(nonneg, p, n) && cerastes_forall(gek, p, mn(p + 1, 2), n)) CERASTES_ENSURES(r, cerastes_reads_range(p, n)) { (void)p; (void)n; (void)c; return 0; }
