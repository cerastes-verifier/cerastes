// audit C-f c02_ptr_member_row_con: q->m[1] in a requires
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int mu(const int *a, const int *u, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n)) { return u == a ? a[0] : -1; }
struct T { int x; int m[2][3]; };
int f(const int *p, struct T *q, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && cerastes_forall(nonneg, p, n) && cerastes_reads(*q) && mu(p, q->m[1], n) == -1) CERASTES_ENSURES(x, cerastes_reads_range(p, n)) { (void)n; return q->x; }
