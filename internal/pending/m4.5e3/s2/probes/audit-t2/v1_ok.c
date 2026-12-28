#include <cerastes.h>
#include <stddef.h>
struct P { int x; int y; };
struct V { struct P t; int k; };
struct H { struct P *h; int z; };
CERASTES_PURE bool x_pos(int i, const struct P *p, int n) { return !(0 <= i && i < n) || p[i].x > 0; }
CERASTES_PURE bool tx_pos(int i, const struct V *p, int n) { return !(0 <= i && i < n) || p[i].t.x > 0; }
struct P g;
struct P g2;
int star_ok(const struct P *q, const struct P *p)
    CERASTES_REQUIRES(cerastes_reads(*q) && p == q)
    CERASTES_REQUIRES(cerastes_forall(x_pos, p, 1))
    CERASTES_ENSURES(r, cerastes_reads(*q) && r > 0)
{ (void)q; (void)p; return q->x; }
int ostar_ok(struct P *q, const struct P *p)
    CERASTES_REQUIRES(cerastes_owns(*q) && p == q)
    CERASTES_REQUIRES(cerastes_forall(x_pos, p, 1))
    CERASTES_ENSURES(r, cerastes_owns(*q) && r > 0)
{ (void)q; (void)p; return q->x; }
int px_ok(const struct P *q, const struct P *p)
    CERASTES_REQUIRES(cerastes_reads(q->x) && p == q)
    CERASTES_REQUIRES(cerastes_forall(x_pos, p, 1))
    CERASTES_ENSURES(r, cerastes_reads(q->x) && r > 0)
{ (void)q; (void)p; return q->x; }
int pt_ok(const struct V *q, const struct V *p)
    CERASTES_REQUIRES(cerastes_reads(q->t) && p == q)
    CERASTES_REQUIRES(cerastes_forall(tx_pos, p, 1))
    CERASTES_ENSURES(r, cerastes_reads(q->t) && r > 0)
{ (void)q; (void)p; return q->t.x; }
int block_ok(struct P *q, const struct P *p)
    CERASTES_REQUIRES(cerastes_owns_block(q) && q != NULL && p == q)
    CERASTES_REQUIRES(cerastes_forall(x_pos, p, 1))
    CERASTES_ENSURES(r, cerastes_owns_block(q) && q != NULL && r > 0)
{ (void)q; (void)p; return q->x; }
int glob_ok(const struct P *p)
    CERASTES_REQUIRES(cerastes_reads(g) && p == &g)
    CERASTES_REQUIRES(cerastes_forall(x_pos, p, 1))
    CERASTES_ENSURES(r, cerastes_reads(g) && r > 0)
{ (void)p; return g.x; }
int globx_ok(const struct P *p)
    CERASTES_REQUIRES(cerastes_reads(g.x) && p == &g)
    CERASTES_REQUIRES(cerastes_forall(x_pos, p, 1))
    CERASTES_ENSURES(r, cerastes_reads(g.x) && r > 0)
{ (void)p; return g.x; }
int load_ok(const struct H *s, const struct P *p)
    CERASTES_REQUIRES(cerastes_reads(s->h) && cerastes_reads(*s->h) && p == s->h)
    CERASTES_REQUIRES(cerastes_forall(x_pos, p, 1))
    CERASTES_ENSURES(r, cerastes_reads(s->h) && cerastes_reads(*s->h) && r > 0)
{ (void)s; (void)p; return s->h->x; }
int rng_ok(const struct P *q, const struct P *p, int n)
    CERASTES_REQUIRES(2 <= n && cerastes_reads_range(q + 1, n - 1) && p == q + 1)
    CERASTES_REQUIRES(cerastes_forall(x_pos, p, n - 1))
    CERASTES_ENSURES(r, 2 <= n && cerastes_reads_range(q + 1, n - 1) && r > 0)
{ (void)q; (void)p; (void)n; return q[1].x; }
int cellk_ok(const struct P *q, const struct P *p)
    CERASTES_REQUIRES(cerastes_reads(*(q + 1)) && p == q + 1)
    CERASTES_REQUIRES(cerastes_forall(x_pos, p, 1))
    CERASTES_ENSURES(r, cerastes_reads(*(q + 1)) && r > 0)
{ (void)q; (void)p; return q[1].x; }
