// audit C-f h12_con_cast_global: contract: (int *)ga of a global array for the unnamed int *u (no qualifier conversion)
#include <cerastes.h>
CERASTES_PURE bool nonneg2(int i, int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int mn2(int *a, int *u, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg2, a, n)) { return u == a ? a[0] : -1; }
static int ga[3] = {1, 2, 3};
int f(int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && cerastes_forall(nonneg2, p, n) && mn2(p, (int *)ga, n) == -1) CERASTES_ENSURES(r, cerastes_reads_range(p, n)) { (void)n; return ga[0] + p[0]; }
