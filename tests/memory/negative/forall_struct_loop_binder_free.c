// expect: error permission @ L26
// mode: c23, c++20
// twin: tests/memory/forall_struct_loop_fill.c
// Pins: 0082 item 4 (F1b): the read `q->y` that the bound variable does not index, in a loop invariant: the function holds `q->x` alone, so the read is unframed (permission), under a claim that holds whatever it is (p[k].x == 0); a framing row against the place of the sibling leaf would let it pass
// Pre-registered from record 0061 item 9 and record 0082 item 4, before any run of this file; corrected after its first run (question 160, program only): the unframed read is any value, so the claim failed to be preserved too; it now holds by `p[k].x == 0`
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

CERASTES_PURE bool x_is_zero_y(int k, const struct P *p, int m, const struct P *q)
{
  return !(0 <= k && k < m) || (q->y == 0 || p[k].x == 0);
}

void other_leaf(const struct P *p, const struct P *q)
    CERASTES_REQUIRES(cerastes_reads_range(p, 2) && cerastes_reads(q->x) && p[0].x == 0 && p[1].x == 0)
    CERASTES_ENSURES(cerastes_reads_range(p, 2) && cerastes_reads(q->x))
{
  (void)p;
  (void)q;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1 && cerastes_forall(x_is_zero_y, p, i, q))  // <- here
  CERASTES_DECREASES(1 - i)
  while (i < 1) {
    i = i + 1;
  }
}
