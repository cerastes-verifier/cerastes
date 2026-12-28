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

CERASTES_PURE bool both(int i, const struct P *a, const struct P *b, int n) { return !(0 <= i && i < n) || a[i].x <= b[i].y; }
CERASTES_PURE bool both_div(int i, const struct P *a, const struct P *b, int n) { return !(0 <= i && i < n) || 100 / (b[i].x - a[i].y - 1) <= 100; }
void f(const struct P *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 1 <= n && cerastes_forall(both, p, p, n) && cerastes_forall(both_div, p, p, n))
{ (void)n; (void)p; }
