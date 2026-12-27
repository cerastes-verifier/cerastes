#include <cerastes.h>
struct P { int x; int y; };
CERASTES_PURE bool x_pos(int i, const P* p, int n) { return !(0 <= i && i < n) || p[i].x > 0; }
struct O { int k; P t; };
struct S { int k; P v[3]; };
O g;
inline constexpr P* where() { return &g.t; }
int f(const P* p)
    CERASTES_REQUIRES(cerastes_reads(g) && p == where() && cerastes_forall(x_pos, p, 1))
    CERASTES_ENSURES(r, cerastes_reads(g) && r > 0)
{ (void)p; return g.t.x; }
