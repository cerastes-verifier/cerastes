#include <cerastes.h>
#include <stddef.h>
struct P { int x; int y; };
struct L { int x; long y; short z; };
struct H { struct P *q; int n; };
CERASTES_PURE bool x_pos(int i, const struct P *p, int n) { return !(0 <= i && i < n) || p[i].x > 0; }
CERASTES_PURE bool x_le_y(int i, const struct L *p, int n) { return !(0 <= i && i < n) || p[i].x <= p[i].y; }
CERASTES_PURE bool z_div(int i, const struct L *p, int n) { return !(0 <= i && i < n) || 100 / p[i].z >= 0; }
CERASTES_PURE bool xy_pos(int i, const struct L *p, int n) { return !(0 <= i && i < n) || (p[i].x > 0 && p[i].y > 0); }

const struct P *f(const struct P *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 1 <= n && cerastes_forall(x_pos, p, n))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == p && cerastes_forall(x_pos, p, n) && 100 / r->y >= 0)
{ (void)n; return p; }
