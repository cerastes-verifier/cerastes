#include <cerastes.h>
struct P { int x; int y; };
[[cerastes::pure]] bool x_pos(int i, const P* p, int n) { return !(0 <= i && i < n) || p[i].x > 0; }
int f(const P& o, const P* p)
    CERASTES_REQUIRES(cerastes_reads(o) && p == &o && cerastes_forall(x_pos, p, 1))
    CERASTES_ENSURES(r, cerastes_reads(o) && r > 0)
{ (void)p; return o.x; }
