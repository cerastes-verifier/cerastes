#include <cerastes.h>
#include <stddef.h>

struct T { int x; int y; };
struct T gt;
struct T gv[3];
CERASTES_PURE bool x_pos(int i, const struct T *p, int n) { return !(0 <= i && i < n) || p[i].x > 0; }
int f(const struct T *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 0 < n && cerastes_owns(gt) && cerastes_forall(x_pos, p, n))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && cerastes_owns(gt) && 0 < r)
{ (void)n; gt.y = 1; return p[0].x; }
int g(const struct T *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 0 < n && cerastes_owns(gv) && cerastes_forall(x_pos, p, n))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && cerastes_owns(gv) && 0 < r)
{ (void)n; gv[0].y = 1; return p[0].x; }
