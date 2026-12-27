#include <cerastes.h>
#include <stddef.h>
struct P { int x; int y; };
struct H { int top; int cap; };
CERASTES_PURE bool pos_below(int i, const struct P *p, const struct H *h) { return !(0 <= i && i < h->top) || p[i].x > 0; }
CERASTES_PURE bool div_below(int i, const struct P *p, const struct H *h) { return !(0 <= i && i < h->top) || 100 / p[i].x >= 0; }
CERASTES_PURE bool pos_below_old(int i, const struct P *p, const struct H *h) { return !(0 <= i && i < cerastes_old(h->top)) || p[i].x > 0; }

CERASTES_PURE bool ai(int i, const int *a, int n, const struct P *p) { return !(0 <= i && i < n) || a[i] > a[p->x]; }
void f(const int *a, int n, const struct P *p)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads(*p) && 0 <= p->x && p->x < n && cerastes_forall(ai, a, n, p))
{ (void)a; (void)n; (void)p; }
