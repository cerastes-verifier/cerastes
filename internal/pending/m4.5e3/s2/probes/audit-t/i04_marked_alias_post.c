#include <cerastes.h>
#include <stddef.h>
struct P { int x; int y; };
CERASTES_PURE bool x_pos(int i, const struct P *p, int n) { return !(0 <= i && i < n) || p[i].x > 0; }
CERASTES_PURE bool x_div(int i, const struct P *p, int n) { return !(0 <= i && i < n) || 100 / p[i].x >= 0; }
CERASTES_PURE bool x_zero(int i, const struct P *p, int n) { return !(0 <= i && i < n) || p[i].x == 0; }

void f(struct P *q CERASTES_MUST_INIT, const struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(q, n) && p == q && n == 1)
    CERASTES_ENSURES(cerastes_owns_range(q, n) && cerastes_forall(x_div, p, n))
{ (void)p; (void)n; q[0].x = 0; q[0].y = 0; }
