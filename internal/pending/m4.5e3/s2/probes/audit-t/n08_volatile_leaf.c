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

struct V { volatile int x; int y; };
CERASTES_PURE bool vx_pos(int i, const struct V *p, int n) { return !(0 <= i && i < n) || p[i].x > 0; }
int f(const struct V *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 1 <= n && cerastes_forall(vx_pos, p, n))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r > 0)
{ (void)n; return p[0].x; }
