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

CERASTES_PURE bool step(int i, const struct P *p, int n) { return !(0 <= i && i < n - 1) || p[i].x <= p[i + 1].y; }

int callee(const struct P *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n == 3 && cerastes_forall(step, p, n))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == 1);
int caller(void) CERASTES_ENSURES(r, r == 1)
{ struct P a[3] = {{1, 0}, {5, 2}, {0, 5}}; return callee(a, 3); }
