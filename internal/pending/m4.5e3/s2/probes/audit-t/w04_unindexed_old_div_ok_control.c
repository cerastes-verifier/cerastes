#include <cerastes.h>
#include <stddef.h>
struct P { int x; int y; };
CERASTES_PURE bool gt_x(int i, const int *a, int n, const struct P *p) { return !(0 <= i && i < n) || a[i] > p->x; }
CERASTES_PURE bool gt_oldx(int i, const int *a, int n, const struct P *p) { return !(0 <= i && i < n) || a[i] > cerastes_old(p->x); }
CERASTES_PURE bool div_x(int i, const int *a, int n, const struct P *p) { return !(0 <= i && i < n) || (0 <= a[i] && a[i] / p->x <= 2147483647); }
CERASTES_PURE bool div_oldx(int i, const int *a, int n, const struct P *p) { return !(0 <= i && i < n) || (0 <= a[i] && a[i] / cerastes_old(p->x) <= 2147483647); }

void f(const int *a, int n, struct P *p)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_owns(*p) && 0 <= n && p->x > 0)
    CERASTES_ENSURES(cerastes_reads_range(a, n) && cerastes_owns(*p) && cerastes_forall(div_oldx, a, n, p))
{ (void)a; (void)n; p->x = 0; }
