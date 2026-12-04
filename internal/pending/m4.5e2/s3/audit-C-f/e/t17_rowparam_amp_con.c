// audit C-f t17_rowparam_amp_con: &r[1] in a requires
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int mr(const int *a, int (*u)[3], int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n)) { return u != 0 ? a[0] : -1; }
int f(const int *p, int r[][3], int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && cerastes_forall(nonneg, p, n) && mr(p, &r[1], n) == 9) CERASTES_ENSURES(x, cerastes_reads_range(p, n)) { (void)n; return r[0][0]; }
