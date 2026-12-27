// expect: error postcondition @ L32
// expect: error postcondition @ L42
// mode: c23, c++20
// twin: tests/memory/forall_struct_unindexed.c
// Pins: 0082 item 2 (F1a) twin: `pick_sib`, `first_sib`: the member read the binder does not index is the member written (`p[r].x`, `p->x`), not its sibling y, which the requires bounds every x by (carries the lint's limit of record 0082 item 11: a binder-free read of the sibling leaf would verify both)
// Pre-registered before its first run, from record 0082 item 11's limit of the lint (Audit TL B3)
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

int pick_sib(const struct P *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n == 2)
    CERASTES_REQUIRES(p[0].x <= p[0].y && p[1].x <= p[0].y)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && 0 <= r && r < n && cerastes_forall(le_at, p, n, r))
{
  (void)p;
  (void)n;
  return 0; // <- here
}

int first_sib(const struct P *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n == 2)
    CERASTES_REQUIRES(p[0].x <= p[0].y && p[1].x <= p[0].y)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == 1 && cerastes_forall(le_first, p, n))
{
  (void)p;
  (void)n;
  return 1; // <- here
}
