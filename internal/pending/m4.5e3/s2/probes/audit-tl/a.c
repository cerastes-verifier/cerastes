#include <cerastes.h>
#include <stddef.h>
struct P { int x; int y; };
CERASTES_PURE bool pos_at(int i, const struct P *p, int n) { return !(0 <= i && i < n) || (p[i].x > 0 && p[i].y > 0); }

int a(const struct P *p, const struct P *q)
    CERASTES_REQUIRES(cerastes_reads(p->x) && cerastes_reads(q->y) && q == p && cerastes_forall(pos_at, p, 1))
    CERASTES_ENSURES(r, cerastes_reads(p->x) && cerastes_reads(q->y) && r == 1)
{ (void)p; (void)q; return 1; }
