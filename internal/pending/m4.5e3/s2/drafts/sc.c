#include <cerastes.h>
#include <stddef.h>
struct V { int *t; int k; struct V *w; };
int *gp;
struct V gs;
CERASTES_PURE bool x_pos(int i, const int *p, int n) { return !(0 <= i && i < n) || p[i] > 0; }
int t_gp(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads(gp) && gp != NULL && cerastes_reads(*gp) && cerastes_reads_range(p, n) && 0 < n && cerastes_forall(x_pos, p, n))
    CERASTES_ENSURES(r, r == 1) { return 1; }
int t_gs(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads(gs) && gs.t != NULL && cerastes_reads(*gs.t) && cerastes_reads_range(p, n) && 0 < n && cerastes_forall(x_pos, p, n))
    CERASTES_ENSURES(r, r == 1) { return 1; }
int t_deep(const int *p, int n, struct V *v)
    CERASTES_REQUIRES(cerastes_owns(*v) && v->w != NULL && cerastes_owns(*v->w) && v->w->t != NULL && cerastes_owns(*v->w->t) && cerastes_reads_range(p, n) && 0 < n && cerastes_forall(x_pos, p, n))
    CERASTES_ENSURES(r, r == 1) { return 1; }
