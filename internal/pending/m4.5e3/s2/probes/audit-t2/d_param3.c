#include <cerastes.h>
#include <stddef.h>
struct P { int x; int y; };
CERASTES_PURE bool x_pos(int i, const struct P *p, int n) { return !(0 <= i && i < n) || p[i].x > 0; }
struct O { int k; struct P t; };
struct S { int k; struct P v[3]; };
CERASTES_PURE bool same(int i, const struct P *p, const struct P *q) { return i < 0 || p == q; }
struct S g; struct P ga[4]; struct O go;
int f(const struct P *q, const struct O *o, const struct P *p)
    CERASTES_REQUIRES(cerastes_reads(*o) && p == q && q == &o->t && cerastes_forall(x_pos, p, 1))
    CERASTES_ENSURES(r, cerastes_reads(*o) && r == 0)
{ (void)p; return 0; }
