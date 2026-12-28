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

enum kind { EMPTY, FULL };
struct C { enum kind k; int v; };
CERASTES_PURE bool k_div(int i, const struct C *p, int n) { return !(0 <= i && i < n) || 100 / (2 - (int)p[i].k) >= 0; }
void f(const struct C *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 1 <= n && cerastes_forall(k_div, p, n))
{ (void)n; (void)p; }
