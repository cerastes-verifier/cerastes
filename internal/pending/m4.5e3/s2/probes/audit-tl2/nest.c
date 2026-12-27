#include <cerastes.h>
#include <stddef.h>
struct T { int x; int y; };
struct In { struct T *a; struct T *b; };
struct V { struct In in; struct T *c; int k; };
CERASTES_PURE bool x_pos(int i, const struct T *p, int n) { return !(0 <= i && i < n) || p[i].x > 0; }
int f(const struct T *p, struct V *v, struct V *w)
    CERASTES_REQUIRES(cerastes_reads(*v) && cerastes_reads(*w) && v->in.a != NULL && cerastes_reads(v->in.a->x) && w->in.b != NULL && cerastes_reads(w->in.b->y) && p == v->in.a && cerastes_forall(x_pos, p, 1))
    CERASTES_ENSURES(r, 0 <= r)
{ (void)p; (void)v; (void)w; return 0; }
