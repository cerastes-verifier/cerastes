// expect: error precondition @ L32
// expect: error precondition @ L55
// mode: c23, c++20
// twin: tests/memory/forall_struct_two_leaves.c
// Pins: 0082 item 3 (F1a) twin: the caller's local array has one element whose y is below its x, so the callee's quantified requires is not met at the call; `bad_item`: the same with a guard that reads a count the binder does not index (`i < h->top`): the bad item is below the count (the twin is `caller_top` of forall_struct_unindexed.c)
// Pre-registered from record 0082 item 3 (F1a), before the code
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

CERASTES_PURE bool ordered_at(int i, const struct P *p, int n)
{
  return !(0 <= i && i < n) || (0 <= p[i].x && p[i].x <= p[i].y);
}

int upper(const struct P *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 2 < n && cerastes_forall(ordered_at, p, n))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && 0 <= r)
{
  (void)n;
  return p[2].y;
}

int caller(void)
    CERASTES_ENSURES(r, 0 <= r)
{
  struct P v[3] = {{0, 1}, {2, 1}, {2, 3}};
  return upper(v, 3); // <- here
}

struct H {
  int top;
};

CERASTES_PURE bool pos_below(int i, const struct P *p, const struct H *h) { return !(0 <= i && i < h->top) || p[i].x > 0; }

int need(const struct P *p, const struct H *h)
    CERASTES_REQUIRES(cerastes_reads_range(p, 2) && cerastes_reads(*h) && 0 <= h->top && h->top <= 2 && cerastes_forall(pos_below, p, h))
    CERASTES_ENSURES(r, cerastes_reads_range(p, 2) && cerastes_reads(*h) && r == 1)
{
  (void)p;
  (void)h;
  return 1;
}

int bad_item(void)
    CERASTES_ENSURES(r, r == 1)
{
  struct P a[2] = {{1, 0}, {0, 0}};
  struct H h = {2};
  return need(a, &h); // <- here
}
