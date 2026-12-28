#include <cerastes.h>
#include <stddef.h>
struct T { int x; int y; };
struct V { struct T *t; int k; };
struct W { struct V v; };
struct T *gp;
struct V gs;
CERASTES_PURE bool x_pos(int i, const struct T *p, int n) { return !(0 <= i && i < n) || p[i].x > 0; }
int t_gp(const struct T *p, int n)
    CERASTES_REQUIRES(cerastes_reads(gp) && gp != NULL && cerastes_reads(*gp) && cerastes_reads_range(p, n) && 0 < n && cerastes_forall(x_pos, p, n))
    CERASTES_ENSURES(r, r == 1) { return 1; }
int t_gs(const struct T *p, int n)
    CERASTES_REQUIRES(cerastes_reads(gs) && gs.t != NULL && cerastes_reads(*gs.t) && cerastes_reads_range(p, n) && 0 < n && cerastes_forall(x_pos, p, n))
    CERASTES_ENSURES(r, r == 1) { return 1; }
int t_nest(const struct T *p, int n, struct W *w)
    CERASTES_REQUIRES(cerastes_reads(*w) && w->v.t != NULL && cerastes_reads(*w->v.t) && cerastes_reads_range(p, n) && 0 < n && cerastes_forall(x_pos, p, n))
    CERASTES_ENSURES(r, r == 1) { return 1; }
int t_blk(const struct T *p, struct T *b)
    CERASTES_REQUIRES(cerastes_owns_block(b) && cerastes_forall(x_pos, p, 1) && p == b)
    CERASTES_ENSURES(r, cerastes_owns_block(b) && r == 1) { return 1; }
int t_blkl(const struct T *p, struct V *v)
    CERASTES_REQUIRES(cerastes_reads(*v) && cerastes_owns_block(v->t) && cerastes_forall(x_pos, p, 1) && p == v->t)
    CERASTES_ENSURES(r, cerastes_reads(*v) && cerastes_owns_block(v->t) && r == 1) { return 1; }
