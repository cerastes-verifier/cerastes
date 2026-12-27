#include <cerastes.h>
#include <stddef.h>
struct P { int x; int y; };
typedef struct P P_t;
CERASTES_PURE bool x_pos(int i, P_t *p, int n) { return !(0 <= i && i < n) || p[i].x > 0; }
int f(const struct P *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 2 <= n && cerastes_forall(x_pos, p, n))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r > 0)
{ (void)n; return p[1].y; }
