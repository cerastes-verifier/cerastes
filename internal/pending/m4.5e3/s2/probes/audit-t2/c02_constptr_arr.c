#include <cerastes.h>
#include <stddef.h>
struct P { int x; int y; };
CERASTES_PURE bool x_pos(int i, const struct P *p, int n) { return !(0 <= i && i < n) || p[i].x > 0; }
struct O { int k; struct P t; };
struct S { int k; struct P v[3]; };
struct P g[4];
static struct P *const q = g;
int f(const struct P *p)
    CERASTES_REQUIRES(cerastes_reads(g) && p == q && cerastes_forall(x_pos, p, 4))
    CERASTES_ENSURES(r, cerastes_reads(g) && r > 0)
{ (void)p; return g[1].x; }
