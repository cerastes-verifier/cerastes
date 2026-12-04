// audit C-f h01_con_cast_amp_q: contract: (const int *)&q[1] for the unnamed parameter (d07 with a same-type cast)
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int mu(const int *a, const int *u, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n)) { return u == a ? a[0] : -1; }
int f(const int *p, const int *q, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && cerastes_forall(nonneg, p, n) && mu(p, (const int *)&q[1], n) == -1) CERASTES_ENSURES(r, cerastes_reads_range(p, n)) { (void)p; (void)q; (void)n; return 0; }
