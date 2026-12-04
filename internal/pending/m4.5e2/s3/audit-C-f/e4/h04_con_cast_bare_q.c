// audit C-f h04_con_cast_bare_q: contract: (const int *)q (control: no element address)
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int mu(const int *a, const int *u, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n)) { return u == a ? a[0] : -1; }
int f(const int *p, const int *q, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && cerastes_forall(nonneg, p, n) && mu(p, (const int *)q, n) == -1) CERASTES_ENSURES(r, cerastes_reads_range(p, n)) { (void)p; (void)q; (void)n; return 0; }
