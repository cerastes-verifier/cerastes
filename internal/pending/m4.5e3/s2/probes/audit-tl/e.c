#include <cerastes.h>
#include <stddef.h>
struct P { int x; int y; };
CERASTES_PURE bool pos_at(int i, const struct P *p, int n) { return !(0 <= i && i < n) || (p[i].x > 0 && p[i].y > 0); }
CERASTES_PURE bool y_pos(int i, const struct P *p, int n) { return !(0 <= i && i < n) || p[i].y > 0; }
CERASTES_PURE bool x_pos(int i, const struct P *p, int n) { return !(0 <= i && i < n) || p[i].x > 0; }
/* the ensures reads y, which it does not hold */
int e1(struct P *p)
    CERASTES_REQUIRES(cerastes_owns(p->x) && cerastes_owns(p->y))
    CERASTES_ENSURES(r, cerastes_owns(p->x) && cerastes_forall(y_pos, p, 1))
{ p->x = 1; p->y = 1; return 1; }
/* first the leaf y, then x */
int e2(const struct P *p, const struct P *q)
    CERASTES_REQUIRES(cerastes_reads(p->x) && cerastes_reads(q->y) && q == p && cerastes_forall(y_pos, p, 1) && cerastes_forall(x_pos, p, 1))
    CERASTES_ENSURES(r, cerastes_reads(p->x) && cerastes_reads(q->y) && r == 1)
{ (void)p; (void)q; return 1; }
