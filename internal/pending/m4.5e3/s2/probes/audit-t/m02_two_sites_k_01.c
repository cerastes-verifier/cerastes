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

CERASTES_PURE bool y_by_k(int i, const struct P *p, int n, int k) { return !(0 <= i && i < n) || (0 <= p[i].y && p[i].y / p[k].x <= 2147483647); }
CERASTES_PURE bool second_pos(int i, const struct P *p, int n) { return !(0 <= i && i < n && i == 1) || p[i].x > 0; }
CERASTES_PURE bool y_by_q(int i, const struct P *p, int n, const struct P *q) { return !(0 <= i && i < n) || (0 <= p[i].y && p[i].y / q->x <= 2147483647); }

void f(const struct P *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && cerastes_forall(second_pos, p, n))
    CERASTES_REQUIRES(cerastes_forall(y_by_k, p, n, 1))
    CERASTES_REQUIRES(cerastes_forall(y_by_k, p, n, 2))
{ (void)n; (void)p; }
