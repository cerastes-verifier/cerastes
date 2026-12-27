// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0082 item 4 (F1a): three framing sites of a quantified read of a member that are not the read's own parameter: a global structure's atom (`global_whole`, `reads(g)`, and `global_member`, `reads(g.x)`, with `p == &g`), an atom behind a loaded pointer (`loaded`, `reads(*s->h)` with `p == s->h`), and a cell atom of another formal (`cell_of_other`, `reads(*q)` with `p == q`); `guard_element` and `guard_load`: a cell atom under a guard that reads an element, or a `y` through a loaded pointer, which the contract says is above 0; each function's `ensures` needs what the clause says of the element `x`
// Registered before its first run from record 0082 item 4 (F1a), after the audit of the lowering found these sites without a test: verifies
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

struct H {
  struct P *h;
  int z;
};

CERASTES_PURE bool x_pos(int i, const struct P *p, int n) { return !(0 <= i && i < n) || p[i].x > 0; }

struct P g;

int global_whole(const struct P *p)
    CERASTES_REQUIRES(cerastes_reads(g) && p == &g)
    CERASTES_REQUIRES(cerastes_forall(x_pos, p, 1))
    CERASTES_ENSURES(r, cerastes_reads(g) && r > 0)
{
  (void)p;
  return g.x;
}

int global_member(const struct P *p)
    CERASTES_REQUIRES(cerastes_reads(g.x) && p == &g)
    CERASTES_REQUIRES(cerastes_forall(x_pos, p, 1))
    CERASTES_ENSURES(r, cerastes_reads(g.x) && r > 0)
{
  (void)p;
  return g.x;
}

int loaded(const struct H *s, const struct P *p)
    CERASTES_REQUIRES(cerastes_reads(s->h) && cerastes_reads(*s->h) && p == s->h)
    CERASTES_REQUIRES(cerastes_forall(x_pos, p, 1))
    CERASTES_ENSURES(r, cerastes_reads(s->h) && cerastes_reads(*s->h) && r > 0)
{
  (void)p;
  return s->h->x;
}

int cell_of_other(const struct P *q, const struct P *p)
    CERASTES_REQUIRES(cerastes_reads(*q) && p == q)
    CERASTES_REQUIRES(cerastes_forall(x_pos, p, 1))
    CERASTES_ENSURES(r, cerastes_reads(*q) && r > 0)
{
  (void)p;
  return q->x;
}

int guard_element(const struct P *p, const struct P *q)
    CERASTES_REQUIRES(cerastes_reads_range(p, 2) && (p[0].y <= 0 || cerastes_reads(*q)))
    CERASTES_REQUIRES(p[0].y > 0 && cerastes_forall(x_pos, q, 1))
    CERASTES_ENSURES(r, cerastes_reads_range(p, 2) && r > 0)
{
  (void)p;
  return q->x;
}

int guard_load(const struct H *s, const struct P *q)
    CERASTES_REQUIRES(cerastes_reads(s->h) && cerastes_reads(*s->h) && (s->h->y <= 0 || cerastes_reads(*q)))
    CERASTES_REQUIRES(s->h->y > 0 && cerastes_forall(x_pos, q, 1))
    CERASTES_ENSURES(r, cerastes_reads(s->h) && cerastes_reads(*s->h) && r > 0)
{
  (void)s;
  return q->x;
}
