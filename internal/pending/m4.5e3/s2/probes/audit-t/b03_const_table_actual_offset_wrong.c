#include <cerastes.h>
#include <stddef.h>
struct P { int x; int y; };
CERASTES_PURE bool x_pos(int i, const struct P *p, int n) { return !(0 <= i && i < n) || p[i].x > 0; }
int need_x(const struct P *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 0 <= n && cerastes_forall(x_pos, p, n))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == 1);

static const struct P tab[3] = {{1, 0}, {2, 0}, {0, 0}};
int caller(void) CERASTES_ENSURES(r, r == 1)
{ return need_x(tab + 1, 2); }
