// audit C-f c06_rowparam_ens: r[1] in an ensures
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int mu(const int *a, const int *u, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n)) { return u == a ? a[0] : -1; }
int f(const int *p, int r[][3], int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && cerastes_forall(nonneg, p, n)) CERASTES_ENSURES(x, cerastes_reads_range(p, n) && mu(p, r[1], n) == -1) { (void)n; return r[0][0]; }
