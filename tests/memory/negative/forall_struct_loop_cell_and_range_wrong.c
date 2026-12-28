// expect: error permission @ L25
// mode: c23, c++20
// twin: tests/memory/forall_struct_loop_cell_and_range.c
// Pins: 0082 item 4 (F1b), question 1981: the cell atom gone, so nothing holds element 0 and the invariant's read p[0].x is unframed (permission); the loop writes from 1, and reads nothing of element 0 elsewhere, so that is the one error
// Pre-registered from record 0061 item 9 and record 0082 item 4, before the code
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

void zero_x(struct P *p, struct P *q, int n)
    CERASTES_REQUIRES(1 <= n && n < 100 && q == p && cerastes_owns_range(p + 1, n - 1))
    CERASTES_ENSURES(cerastes_owns_range(p + 1, n - 1))
{
  (void)q;
  int i = 1;
  CERASTES_INVARIANT(1 <= i && i <= n && cerastes_forall(x_is_zero, p, i))  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i].x = 0;
    i = i + 1;
  }
}
