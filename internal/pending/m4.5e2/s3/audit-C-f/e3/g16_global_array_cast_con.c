// audit C-f g16: (const int *)ga of a global array in a requires
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int mu(const int *a, const int *u, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n)) { return u == a ? a[0] : -1; }
static int ga[3] = {1, 2, 3};
int f(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && cerastes_forall(nonneg, p, n) && mu(p, (const int *)ga, n) == -1) CERASTES_ENSURES(x, cerastes_reads_range(p, n)) { (void)n; return ga[0] + p[0]; }
