// expect: error permission @ L32
// expect: error permission @ L46
// expect: error permission @ L59
// mode: c23, c++20
// twin: tests/memory/forall_struct_loop_fill.c
// Pins: 0082 item 4 (F1b), question 1981: the framing row of a leaf against the loop's places, one error each: `later` reads p[0..i) while p holds 2 elements, so the entry row holds (nothing is read) and only the row at the END of the body fails, when i is 3; `sibling_cell` holds reads(q->x) and reads p[0].y through the cell's slot (q == p), another leaf of the same cell, which the range p + 1 does not cover; `below` holds p[1..3) (reads_range(p + 1, 2)) and reads p[0].x, one element under the range
// Pre-registered from record 0061 item 9 and record 0082 item 4 (F1b), before the code; corrected after its first run (question 160): a loop invariant over `p[k]` where `p` has no range is rejected (decision 0064 item 10), so those two functions are in forall_struct_loop_reject.c, and `sibling_cell` (a cell of the sibling member beside a range) stands for them
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

CERASTES_PURE bool x_is_zero(int k, const struct P *p, int m)
{
  return !(0 <= k && k < m) || p[k].x == 0;
}

CERASTES_PURE bool y_is_zero(int k, const struct P *p, int m)
{
  return !(0 <= k && k < m) || p[k].y == 0;
}

void later(const struct P *p)
    CERASTES_REQUIRES(cerastes_reads_range(p, 2) && cerastes_forall(x_is_zero, p, 2))
    CERASTES_ENSURES(cerastes_reads_range(p, 2))
{
  (void)p;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && cerastes_forall(x_is_zero, p, i))  // <- here
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i = i + 1;
  }
}

void sibling_cell(const struct P *p, const struct P *q)
    CERASTES_REQUIRES(q == p && cerastes_reads(q->x) && cerastes_reads_range(p + 1, 2))
    CERASTES_ENSURES(cerastes_reads(q->x) && cerastes_reads_range(p + 1, 2))
{
  (void)p;
  (void)q;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1 && cerastes_forall(y_is_zero, p, i))  // <- here
  CERASTES_DECREASES(1 - i)
  while (i < 1) {
    i = i + 1;
  }
}

void below(const struct P *p)
    CERASTES_REQUIRES(cerastes_reads_range(p + 1, 2) && cerastes_forall(x_is_zero, p + 1, 2))
    CERASTES_ENSURES(cerastes_reads_range(p + 1, 2))
{
  (void)p;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1 && cerastes_forall(x_is_zero, p, 1))  // <- here
  CERASTES_DECREASES(1 - i)
  while (i < 1) {
    i = i + 1;
  }
}
