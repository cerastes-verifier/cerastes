#include <cerastes.h>
#include <stddef.h>
struct P { int x; int y; };
struct R { int y; int x; };
struct L { int x; long y; };
CERASTES_PURE bool x_pos(int i, const struct P *p, int n) { return !(0 <= i && i < n) || p[i].x > 0; }
CERASTES_PURE bool y_pos(int i, const struct P *p, int n) { return !(0 <= i && i < n) || p[i].y > 0; }
CERASTES_PURE bool x_div(int i, const struct P *p, int n) { return !(0 <= i && i < n) || 100 / p[i].x >= 0; }
CERASTES_PURE bool y_div(int i, const struct P *p, int n) { return !(0 <= i && i < n) || 100 / p[i].y >= 0; }
CERASTES_PURE bool x_zero(int i, const struct P *p, int n) { return !(0 <= i && i < n) || p[i].x == 0; }
CERASTES_PURE bool first_pos(int i, const struct P *p, int n) { return !(0 <= i && i < n && i == 0) || p[i].x > 0; }

CERASTES_PURE bool div_y(int i, const int *a, int n, const struct P *p) { return !(0 <= i && i < n) || (a[i] - p->y != 0 && a[i] - p->y != -1 && -1000 <= a[i] - p->y && 100 / (a[i] - p->y) <= 100); }
CERASTES_PURE bool gt_y(int i, const int *a, int n, const struct P *p) { return !(0 <= i && i < n) || (a[i] > p->y && a[i] < 100 && p->y > -100); }
void f(const int *a, int n, const struct P *p)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads(*p) && 0 <= n && cerastes_forall(gt_y, a, n, p) && cerastes_forall(div_y, a, n, p))
{ (void)a; (void)n; (void)p; }
