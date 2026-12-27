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

CERASTES_PURE bool eq_second(int i, const struct P *q, int n, const struct P *p) { return !(0 <= i && i < n) || q[i].x == p[1].x; }
void f(struct P *p CERASTES_REF_TO_UNINIT, const struct P *q, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, 2) && cerastes_reads_range(q, n) && cerastes_forall(eq_second, q, n, p))
    CERASTES_ENSURES(cerastes_owns_range(p, 2) && cerastes_reads_range(q, n))
{ (void)q; (void)n; p[0].x = 0; }
