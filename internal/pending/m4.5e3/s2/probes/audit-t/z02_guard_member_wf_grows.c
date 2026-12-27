#include <cerastes.h>
#include <stddef.h>
struct P { int x; int y; };
struct H { int top; int cap; };
CERASTES_PURE bool pos_below(int i, const struct P *p, const struct H *h) { return !(0 <= i && i < h->top) || p[i].x > 0; }
CERASTES_PURE bool div_below(int i, const struct P *p, const struct H *h) { return !(0 <= i && i < h->top) || 100 / p[i].x >= 0; }
CERASTES_PURE bool pos_below_old(int i, const struct P *p, const struct H *h) { return !(0 <= i && i < cerastes_old(h->top)) || p[i].x > 0; }

void f(const struct P *p, struct H *h)
    CERASTES_REQUIRES(cerastes_reads_range(p, 4) && cerastes_owns(*h) && 0 <= h->top && h->top <= 3 && cerastes_forall(pos_below, p, h))
    CERASTES_ENSURES(cerastes_reads_range(p, 4) && cerastes_owns(*h) && 0 <= h->top && h->top <= 4 && cerastes_forall(div_below, p, h))
{ (void)p; h->top = h->top + 1; }
