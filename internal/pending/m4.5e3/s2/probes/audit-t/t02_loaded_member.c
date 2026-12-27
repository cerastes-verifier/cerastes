#include <cerastes.h>
#include <stddef.h>
struct P { int x; int y; };
struct L { int x; long y; short z; };
struct H { struct P *q; int n; };
CERASTES_PURE bool x_pos(int i, const struct P *p, int n) { return !(0 <= i && i < n) || p[i].x > 0; }
CERASTES_PURE bool x_le_y(int i, const struct L *p, int n) { return !(0 <= i && i < n) || p[i].x <= p[i].y; }
CERASTES_PURE bool z_div(int i, const struct L *p, int n) { return !(0 <= i && i < n) || 100 / p[i].z >= 0; }
CERASTES_PURE bool xy_pos(int i, const struct L *p, int n) { return !(0 <= i && i < n) || (p[i].x > 0 && p[i].y > 0); }

void f(const struct H *h, const struct P *p)
    CERASTES_REQUIRES(cerastes_reads(*h) && cerastes_reads(*h->q) && p == h->q && cerastes_forall(x_pos, p, 1))
    CERASTES_REQUIRES(100 / h->q->y >= 0)
{ (void)p; (void)h; }
