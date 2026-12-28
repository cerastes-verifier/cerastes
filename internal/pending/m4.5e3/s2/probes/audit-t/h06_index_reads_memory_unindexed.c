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

CERASTES_PURE bool y_by_ind(int i, const struct P *p, int n) { return !(0 <= i && i < n) || (0 <= p[i].y && p[i].y / p[p->y].x <= 2147483647); }
void f(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 2 <= n && p[0].y == 0)
    CERASTES_ENSURES(cerastes_owns_range(p, n) && cerastes_forall(first_pos, p, n) && p[0].y == 1 && cerastes_forall(y_by_ind, p, n))
{ (void)n; p[0].x = 1; p[0].y = 1; p[1].x = 0; }
