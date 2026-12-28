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

void f(const struct P *p, struct P *q)
    CERASTES_REQUIRES(cerastes_reads(*(p + 1)) && cerastes_owns_range(q, 1) && q == p && cerastes_forall(x_pos, q, 1) && cerastes_forall(x_pos, p + 1, 1))
    CERASTES_ENSURES(cerastes_reads(*(p + 1)) && cerastes_owns_range(q, 1) && cerastes_forall(x_pos, p + 1, 1) && cerastes_forall(x_div, q, 1))
{ q[0].x = 0; }
