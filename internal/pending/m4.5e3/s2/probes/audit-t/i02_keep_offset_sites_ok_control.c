#include <cerastes.h>
#include <stddef.h>
struct P { int x; int y; };
CERASTES_PURE bool x_pos(int i, const struct P *p, int n) { return !(0 <= i && i < n) || p[i].x > 0; }
CERASTES_PURE bool x_div(int i, const struct P *p, int n) { return !(0 <= i && i < n) || 100 / p[i].x >= 0; }
CERASTES_PURE bool x_zero(int i, const struct P *p, int n) { return !(0 <= i && i < n) || p[i].x == 0; }

void f(const struct P *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 2 <= n && cerastes_forall(x_pos, p + 1, n - 1))
    CERASTES_ENSURES(cerastes_reads_range(p, n) && cerastes_forall(x_div, p + 1, n - 1))
{ (void)n; (void)p; }
