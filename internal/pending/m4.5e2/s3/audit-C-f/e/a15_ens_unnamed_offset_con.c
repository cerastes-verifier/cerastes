// audit C-f a15_ens_unnamed_offset_con: eu(p, p + 1, n) in a requires: rejected
#include <cerastes.h>
CERASTES_PURE bool taut(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0 || a[i] < 0; }
CERASTES_PURE int eu(const int *a, const int *u, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n) CERASTES_ENSURES(r, cerastes_forall(taut, a, n)) { return u == a ? a[0] : -1; }
int f(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && eu(p, p + 1, n) == -1) CERASTES_ENSURES(x, cerastes_reads_range(p, n)) { (void)n; return p[0]; }
