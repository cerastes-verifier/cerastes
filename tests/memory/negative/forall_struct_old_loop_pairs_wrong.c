// expect: error invariant-preserved @ L30
// expect: error invariant-entry @ L43
// mode: c23, c++20
// twin: tests/memory/forall_struct_old_loop_pairs.c
// Pins: 0082 item 9 (A2): `shift_down_order` shifts from the bottom, so that p[0].y goes everywhere; `no_agreement` reads the entry value of q's y (q read only) for p's without the `requires` that makes them agree. One element in `no_agreement`: with more, or with a write through a second range, the false claim takes minutes (question 1982)
// Pre-registered from record 0082 item 9 and record 0065 item 14, before the run
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

CERASTES_PURE bool shifted(int k, const struct P *p, int lo, int m)
{
  return !(lo <= k && k < m - 1) || p[k + 1].y == cerastes_old(p[k].y);
}

CERASTES_PURE bool was_q(int k, const struct P *p, const struct P *q, int m)
{
  return !(0 <= k && k < m) || p[k].y == cerastes_old(q[k].y);
}

void shift_down_order(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 <= n && n <= 4)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  int i = 1;
  CERASTES_INVARIANT(1 <= i && i <= n && cerastes_forall(shifted, p, 0, i))  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i].y = p[i - 1].y;
    i = i + 1;
  }
}

void no_agreement(struct P *p, struct P *q, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && cerastes_reads_range(q, n) && n == 1)
    CERASTES_ENSURES(cerastes_owns_range(p, n) && cerastes_reads_range(q, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(was_q, p, q, n))  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i].x = q[i].x;
    i = i + 1;
  }
}
