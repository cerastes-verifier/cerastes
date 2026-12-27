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

CERASTES_PREDICATE bool all_pos(const struct P *p, int n)
{ return cerastes_reads_range(p, n) && cerastes_forall(x_pos, p, n); }
int f(const struct P *p, int n)
    CERASTES_REQUIRES(all_pos(p, n) && 1 <= n)
    CERASTES_ENSURES(r, all_pos(p, n) && r > 0)
{ CERASTES_UNFOLD(all_pos(p, n)); int v = p[0].y; CERASTES_FOLD(all_pos(p, n)); return v; }
