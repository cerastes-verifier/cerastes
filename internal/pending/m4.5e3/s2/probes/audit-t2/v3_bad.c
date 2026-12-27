#include <cerastes.h>
#include <stddef.h>
struct P { int x; int y; };
struct V { struct P t; int k; };
struct H { struct P *h; int z; };
CERASTES_PURE bool x_pos(int i, const struct P *p, int n) { return !(0 <= i && i < n) || p[i].x > 0; }
CERASTES_PURE bool tx_pos(int i, const struct V *p, int n) { return !(0 <= i && i < n) || p[i].t.x > 0; }
struct P g;
struct P g2;
// star 0
int star_bad0(const struct P *q, const struct P *p)
    CERASTES_REQUIRES(cerastes_reads(*q) && p == q)
    CERASTES_REQUIRES(cerastes_forall(x_pos, p, 2))
    CERASTES_ENSURES(r, cerastes_reads(*q) && r == 0)
{ (void)q; (void)p; return 0; }
// ostar 0
int ostar_bad0(struct P *q, const struct P *p)
    CERASTES_REQUIRES(cerastes_owns(*q) && q != NULL)
    CERASTES_REQUIRES(cerastes_forall(x_pos, p, 1))
    CERASTES_ENSURES(r, cerastes_owns(*q) && r == 0)
{ (void)q; (void)p; return 0; }
// px 0
int px_bad0(const struct P *q, const struct P *p)
    CERASTES_REQUIRES(cerastes_reads(q->y) && p == q)
    CERASTES_REQUIRES(cerastes_forall(x_pos, p, 1))
    CERASTES_ENSURES(r, cerastes_reads(q->y) && r == 0)
{ (void)q; (void)p; return 0; }
// pt 0
int pt_bad0(const struct V *q, const struct V *p)
    CERASTES_REQUIRES(cerastes_reads(q->k) && p == q)
    CERASTES_REQUIRES(cerastes_forall(tx_pos, p, 1))
    CERASTES_ENSURES(r, cerastes_reads(q->k) && r == 0)
{ (void)q; (void)p; return 0; }
// pt 1
int pt_bad1(const struct V *q, const struct V *p)
    CERASTES_REQUIRES(cerastes_reads(q->t.y) && p == q)
    CERASTES_REQUIRES(cerastes_forall(tx_pos, p, 1))
    CERASTES_ENSURES(r, cerastes_reads(q->t.y) && r == 0)
{ (void)q; (void)p; return 0; }
// block 0
int block_bad0(struct P *q, const struct P *p)
    CERASTES_REQUIRES(cerastes_owns_block(q) && q != NULL && p == q)
    CERASTES_REQUIRES(cerastes_forall(x_pos, p, 2))
    CERASTES_ENSURES(r, cerastes_owns_block(q) && q != NULL && r == 0)
{ (void)q; (void)p; return 0; }
// glob 0
int glob_bad0(const struct P *p)
    CERASTES_REQUIRES(cerastes_reads(g) && p == &g2)
    CERASTES_REQUIRES(cerastes_forall(x_pos, p, 1))
    CERASTES_ENSURES(r, cerastes_reads(g) && r == 0)
{ (void)p; return 0; }
// glob 1
int glob_bad1(const struct P *p)
    CERASTES_REQUIRES(cerastes_reads(g) && p == &g)
    CERASTES_REQUIRES(cerastes_forall(x_pos, p, 2))
    CERASTES_ENSURES(r, cerastes_reads(g) && r == 0)
{ (void)p; return 0; }
// globx 0
int globx_bad0(const struct P *p)
    CERASTES_REQUIRES(cerastes_reads(g.y) && p == &g)
    CERASTES_REQUIRES(cerastes_forall(x_pos, p, 1))
    CERASTES_ENSURES(r, cerastes_reads(g.y) && r == 0)
{ (void)p; return 0; }
// load 0
int load_bad0(const struct H *s, const struct P *p)
    CERASTES_REQUIRES(cerastes_reads(s->h) && cerastes_reads(*s->h) && p != NULL)
    CERASTES_REQUIRES(cerastes_forall(x_pos, p, 1))
    CERASTES_ENSURES(r, cerastes_reads(s->h) && cerastes_reads(*s->h) && r == 0)
{ (void)s; (void)p; return 0; }
// rng 0
int rng_bad0(const struct P *q, const struct P *p, int n)
    CERASTES_REQUIRES(2 <= n && cerastes_reads_range(q + 1, n - 1) && p == q)
    CERASTES_REQUIRES(cerastes_forall(x_pos, p, n - 1))
    CERASTES_ENSURES(r, 2 <= n && cerastes_reads_range(q + 1, n - 1) && r == 0)
{ (void)q; (void)p; (void)n; return 0; }
// rng 1
int rng_bad1(const struct P *q, const struct P *p, int n)
    CERASTES_REQUIRES(2 <= n && cerastes_reads_range(q + 1, n - 1) && p == q + 1)
    CERASTES_REQUIRES(cerastes_forall(x_pos, p, n))
    CERASTES_ENSURES(r, 2 <= n && cerastes_reads_range(q + 1, n - 1) && r == 0)
{ (void)q; (void)p; (void)n; return 0; }
// cellk 0
int cellk_bad0(const struct P *q, const struct P *p)
    CERASTES_REQUIRES(cerastes_reads(*(q + 1)) && p == q)
    CERASTES_REQUIRES(cerastes_forall(x_pos, p, 1))
    CERASTES_ENSURES(r, cerastes_reads(*(q + 1)) && r == 0)
{ (void)q; (void)p; return 0; }
