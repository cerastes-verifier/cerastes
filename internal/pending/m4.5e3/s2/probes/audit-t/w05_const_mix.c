#include <cerastes.h>
#include <stddef.h>
struct P { int x; int y; };
CERASTES_PURE bool x_pos_c(int i, const struct P *p, int n) { return !(0 <= i && i < n) || p[i].x > 0; }
CERASTES_PURE bool x_div_m(int i, struct P *p, int n) { return !(0 <= i && i < n) || 100 / p[i].x >= 0; }
void f(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 <= n && cerastes_forall(x_pos_c, p, n) && cerastes_forall(x_div_m, p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{ (void)n; (void)p; }
