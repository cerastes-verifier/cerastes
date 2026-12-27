#include <cerastes.h>
#include <stddef.h>
struct P { int x; int y; };
CERASTES_PURE bool mix(int i, const struct P *p, int n) { return !(0 <= i && i < n) || (cerastes_old(p[i].x) > 0 && 100 / p[i].x >= 0 && p[i].y == 0); }
void f(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && n == 1 && p[0].x > 0)
    CERASTES_ENSURES(cerastes_owns_range(p, n) && cerastes_forall(mix, p, n))
{ (void)n; p[0].x = 0; p[0].y = 0; }
