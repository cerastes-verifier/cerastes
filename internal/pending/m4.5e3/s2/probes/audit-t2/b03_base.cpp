#include <cerastes.h>
struct P { int x; int y; };
[[cerastes::pure]] bool x_pos(int i, const P* p, int n) { return !(0 <= i && i < n) || p[i].x > 0; }
struct D : P { int z; };
int f(const D* d, const P* p)
    CERASTES_REQUIRES(cerastes_reads(*d) && p == d && cerastes_forall(x_pos, p, 1))
    CERASTES_ENSURES(r, cerastes_reads(*d) && r > 0)
{ (void)p; return d->x; }
