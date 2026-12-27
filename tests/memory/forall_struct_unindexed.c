// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0082 item 2 (F1a): member reads under a quantifier that the binder does not index: p[r].x (r the result) and p->x; the stack: a guard that reads a count the binder does not index (`i < h->top`), in a callee that pushes and keeps the clause up to the old count, and in a caller whose bad item is above the count
// Pre-registered from record 0082 item 2 (F1a), before the code: verifies
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

CERASTES_PURE bool le_at(int i, const struct P *p, int n, int r)
{
  return !(0 <= i && i < n) || p[i].x <= p[r].x;
}

CERASTES_PURE bool le_first(int i, const struct P *p, int n)
{
  return !(0 <= i && i < n) || p[i].x <= p->x;
}

int pick_max2(const struct P *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n == 2)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && 0 <= r && r < n && cerastes_forall(le_at, p, n, r))
{
  (void)n;
  return p[0].x >= p[1].x ? 0 : 1;
}

int below_first(const struct P *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n == 2 && cerastes_forall(le_first, p, n))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == 1)
{
  (void)n;
  return p[1].x <= p[0].x;
}

struct H {
  int top;
};

CERASTES_PURE bool pos_below(int i, const struct P *p, const struct H *h) { return !(0 <= i && i < h->top) || p[i].x > 0; }

CERASTES_PURE bool pos_below_old(int i, const struct P *p, const struct H *h) { return !(0 <= i && i < cerastes_old(h->top)) || p[i].x > 0; }

void grow(const struct P *p, struct H *h)
    CERASTES_REQUIRES(cerastes_reads_range(p, 4) && cerastes_owns(*h) && 0 <= h->top && h->top <= 3 && cerastes_forall(pos_below, p, h))
    CERASTES_ENSURES(cerastes_reads_range(p, 4) && cerastes_owns(*h) && cerastes_forall(pos_below_old, p, h))
{
  (void)p;
  h->top = h->top + 1;
}

int need(const struct P *p, const struct H *h)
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
  struct H h = {1};
  return need(a, &h);
}
