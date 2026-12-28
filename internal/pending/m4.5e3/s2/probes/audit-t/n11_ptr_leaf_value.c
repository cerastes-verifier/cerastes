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

struct Q { int *link; int v; };
CERASTES_PURE bool no_link(int i, const struct Q *p, int n) { return !(0 <= i && i < n) || p[i].link == NULL; }
void set(struct Q *p, int *t, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && n == 1 && cerastes_owns(*t))
    CERASTES_ENSURES(cerastes_owns_range(p, n) && cerastes_owns(*t) && cerastes_forall(no_link, p, n))
{ (void)n; p[0].link = t; }
