// audit C-f c03_value_member_row_con: t.m[1] of a by-value structure in a requires
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int mu(const int *a, const int *u, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n)) { return u == a ? a[0] : -1; }
struct V { int x; int m[1][2]; };
int f(const int *p, struct V t, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && cerastes_forall(nonneg, p, n) && mu(p, t.m[0], n) == -1) CERASTES_ENSURES(x, cerastes_reads_range(p, n)) { (void)n; return t.x; }
