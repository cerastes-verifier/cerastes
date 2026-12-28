// expect: error postcondition @ L27
// expect: error postcondition @ L42
// expect: error postcondition @ L52
// mode: c23, c++20
// twin: tests/memory/forall_struct_unindexed.c
// Pins: 0082 item 2 (F1a) twin: the function returns 0 without comparing, so the clause that says p[r].x is the largest x fails; `pick_other`, `first_other`: the member read the binder does not index (`p[r].x`, `p->x`) is of `p`, not of `q`, another pointer to the same type that the facts speak of (carries the lint's limit of record 0082 item 11: a binder-free read over the wrong root would verify both)
// Pre-registered from record 0082 item 2 (F1a), before the code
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

int pick_max2(const struct P *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n == 2)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && 0 <= r && r < n && cerastes_forall(le_at, p, n, r))
{
  (void)p;
  (void)n;
  return 0; // <- here
}

CERASTES_PURE bool le_first(int i, const struct P *p, int n)
{
  return !(0 <= i && i < n) || p[i].x <= p->x;
}

int pick_other(const struct P *p, const struct P *q, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && cerastes_reads(q->x) && n == 2)
    CERASTES_REQUIRES(p[0].x <= q->x && p[1].x <= q->x)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && cerastes_reads(q->x) && 0 <= r && r < n && cerastes_forall(le_at, p, n, r))
{
  (void)q;
  (void)n;
  return 0; // <- here
}

int first_other(const struct P *p, const struct P *q, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && cerastes_reads(q->x) && n == 2)
    CERASTES_REQUIRES(p[0].x <= q->x && p[1].x <= q->x)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && cerastes_reads(q->x) && r == 1 && cerastes_forall(le_first, p, n))
{
  (void)q;
  (void)n;
  return 1; // <- here
}
