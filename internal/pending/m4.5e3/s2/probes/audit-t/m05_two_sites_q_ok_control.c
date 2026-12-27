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

void f(const struct P *p, int n, const struct P *q, const struct P *s)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && cerastes_reads(*q) && cerastes_reads(*s) && 3 <= n && q->x > 0 && s->x > 0 && cerastes_forall(y_by_q, p, n, q) && cerastes_forall(y_by_q, p, n, s))
{ (void)n; (void)p; (void)q; (void)s; }
