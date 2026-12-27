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

struct O { struct P a; struct P b; };
CERASTES_PURE bool bx_pos(int i, const struct O *p, int n) { return !(0 <= i && i < n) || p[i].b.x > 0; }
CERASTES_PURE bool bx_div(int i, const struct O *p, int n) { return !(0 <= i && i < n) || 100 / p[i].b.x >= 0; }
void f(struct O *p)
    CERASTES_REQUIRES(cerastes_reads(p->a) && cerastes_owns(p->b) && cerastes_forall(bx_pos, p, 1))
    CERASTES_ENSURES(cerastes_reads(p->a) && cerastes_owns(p->b) && cerastes_forall(bx_div, p, 1))
{ p->b.x = 0; }
