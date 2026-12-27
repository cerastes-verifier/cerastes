#include <cerastes.h>
#include <stddef.h>
struct P { int x; int y; };
struct V { struct P t; int k; };
struct H { struct P *h; int z; };
CERASTES_PURE bool x_pos(int i, const struct P *p, int n) { return !(0 <= i && i < n) || p[i].x > 0; }
CERASTES_PURE bool tx_pos(int i, const struct V *p, int n) { return !(0 <= i && i < n) || p[i].t.x > 0; }
struct P g;
struct P g2;
int star_vac(const struct P *q, const struct P *p)
    CERASTES_REQUIRES(cerastes_reads(*q) && p == q)
    CERASTES_REQUIRES(cerastes_forall(x_pos, p, 1))
    CERASTES_ENSURES(r, cerastes_reads(*q) && r > 1)
{ (void)q; (void)p; return q->x; }
int ostar_vac(struct P *q, const struct P *p)
    CERASTES_REQUIRES(cerastes_owns(*q) && p == q)
    CERASTES_REQUIRES(cerastes_forall(x_pos, p, 1))
    CERASTES_ENSURES(r, cerastes_owns(*q) && r > 1)
{ (void)q; (void)p; return q->x; }
int px_vac(const struct P *q, const struct P *p)
    CERASTES_REQUIRES(cerastes_reads(q->x) && p == q)
    CERASTES_REQUIRES(cerastes_forall(x_pos, p, 1))
    CERASTES_ENSURES(r, cerastes_reads(q->x) && r > 1)
{ (void)q; (void)p; return q->x; }
int pt_vac(const struct V *q, const struct V *p)
    CERASTES_REQUIRES(cerastes_reads(q->t) && p == q)
    CERASTES_REQUIRES(cerastes_forall(tx_pos, p, 1))
    CERASTES_ENSURES(r, cerastes_reads(q->t) && r > 1)
{ (void)q; (void)p; return q->t.x; }
int block_vac(struct P *q, const struct P *p)
    CERASTES_REQUIRES(cerastes_owns_block(q) && q != NULL && p == q)
    CERASTES_REQUIRES(cerastes_forall(x_pos, p, 1))
    CERASTES_ENSURES(r, cerastes_owns_block(q) && q != NULL && r > 1)
{ (void)q; (void)p; return q->x; }
int glob_vac(const struct P *p)
    CERASTES_REQUIRES(cerastes_reads(g) && p == &g)
    CERASTES_REQUIRES(cerastes_forall(x_pos, p, 1))
    CERASTES_ENSURES(r, cerastes_reads(g) && r > 1)
{ (void)p; return g.x; }
int globx_vac(const struct P *p)
    CERASTES_REQUIRES(cerastes_reads(g.x) && p == &g)
    CERASTES_REQUIRES(cerastes_forall(x_pos, p, 1))
    CERASTES_ENSURES(r, cerastes_reads(g.x) && r > 1)
{ (void)p; return g.x; }
int load_vac(const struct H *s, const struct P *p)
    CERASTES_REQUIRES(cerastes_reads(s->h) && cerastes_reads(*s->h) && p == s->h)
    CERASTES_REQUIRES(cerastes_forall(x_pos, p, 1))
    CERASTES_ENSURES(r, cerastes_reads(s->h) && cerastes_reads(*s->h) && r > 1)
{ (void)s; (void)p; return s->h->x; }
int rng_vac(const struct P *q, const struct P *p, int n)
    CERASTES_REQUIRES(2 <= n && cerastes_reads_range(q + 1, n - 1) && p == q + 1)
    CERASTES_REQUIRES(cerastes_forall(x_pos, p, n - 1))
    CERASTES_ENSURES(r, 2 <= n && cerastes_reads_range(q + 1, n - 1) && r > 1)
{ (void)q; (void)p; (void)n; return q[1].x; }
int cellk_vac(const struct P *q, const struct P *p)
    CERASTES_REQUIRES(cerastes_reads(*(q + 1)) && p == q + 1)
    CERASTES_REQUIRES(cerastes_forall(x_pos, p, 1))
    CERASTES_ENSURES(r, cerastes_reads(*(q + 1)) && r > 1)
{ (void)q; (void)p; return q[1].x; }

// the new functions of the three must-verify tests: no row expected below
CERASTES_PURE bool x_div(int i, const struct P *p, int n) { return !(0 <= i && i < n) || 100 / p[i].x >= 0; }
void keep_inner(const struct V *v)
    CERASTES_REQUIRES(cerastes_reads(v->t) && cerastes_forall(tx_pos, v, 1))
    CERASTES_ENSURES(cerastes_reads(v->t) && cerastes_forall(tx_pos, v, 1))
{
  (void)v;
}
void keep_tail(const struct P *p, int n)
    CERASTES_REQUIRES(2 <= n && cerastes_reads_range(p + 1, n - 1) && cerastes_forall(x_pos, p + 1, n - 1))
    CERASTES_ENSURES(cerastes_reads_range(p + 1, n - 1) && cerastes_forall(x_div, p + 1, n - 1))
{
  (void)p;
  (void)n;
}
struct T {
  int top;
};

CERASTES_PURE bool pos_below(int i, const struct P *p, const struct T *h) { return !(0 <= i && i < h->top) || p[i].x > 0; }

CERASTES_PURE bool pos_below_old(int i, const struct P *p, const struct T *h) { return !(0 <= i && i < cerastes_old(h->top)) || p[i].x > 0; }

void grow(const struct P *p, struct T *h)
    CERASTES_REQUIRES(cerastes_reads_range(p, 4) && cerastes_owns(*h) && 0 <= h->top && h->top <= 3 && cerastes_forall(pos_below, p, h))
    CERASTES_ENSURES(cerastes_reads_range(p, 4) && cerastes_owns(*h) && cerastes_forall(pos_below_old, p, h))
{
  (void)p;
  h->top = h->top + 1;
}

int need(const struct P *p, const struct T *h)
    CERASTES_REQUIRES(cerastes_reads_range(p, 2) && cerastes_reads(*h) && 0 <= h->top && h->top <= 2 && cerastes_forall(pos_below, p, h))
    CERASTES_ENSURES(r, cerastes_reads_range(p, 2) && cerastes_reads(*h) && r == 1)
{
  (void)p;
  (void)h;
  return 1;
}

int caller_top(void)
    CERASTES_ENSURES(r, r == 1)
{
  struct P a[2] = {{1, 0}, {0, 0}};
  struct T h = {1};
  return need(a, &h);
}
