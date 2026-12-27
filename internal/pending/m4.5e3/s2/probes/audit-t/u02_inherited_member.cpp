#include <cerastes.h>
#include <stddef.h>
struct P { int x; int y; };
struct D : P { int z; };
CERASTES_PURE bool dx_pos(int i, const D *p, int n) { return !(0 <= i && i < n) || p[i].x > 0; }
int f(const D *d, int n)
    CERASTES_REQUIRES(cerastes_reads_range(d, n) && 2 <= n && cerastes_forall(dx_pos, d, n))
    CERASTES_ENSURES(r, cerastes_reads_range(d, n) && r > 0)
{ (void)n; return d[1].z; }
