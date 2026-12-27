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

void f(struct P *p, int n, int c)
    CERASTES_REQUIRES((c == 0 || cerastes_reads_range(p, n)) && (c != 0 || cerastes_owns_range(p, n)) && 1 <= n && cerastes_forall(x_pos, p, n))
    CERASTES_ENSURES((c == 0 || cerastes_reads_range(p, n)) && (c != 0 || cerastes_owns_range(p, n)) && cerastes_forall(x_div, p, n))
{ (void)n; if (c == 0) { p[0].x = 0; } }
