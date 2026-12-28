// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0082 item 4 (F1b), question 1981: a quantified invariant over p from 0, where element 0 is held by a cell atom and the rest by a range: the read p[0].x is framed by the cell's place and the others by the range's. The cell atom is on a second parameter q == p (`owns(*p)` beside `owns_range` of p itself is refused: record 0060 item 1)
// Pre-registered from record 0082 item 4 and question 1981, before the code: verifies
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
    CERASTES_REQUIRES(1 <= n && n < 100 && q == p && cerastes_owns(*q) && cerastes_owns_range(p + 1, n - 1))
    CERASTES_ENSURES(cerastes_owns(*q) && cerastes_owns_range(p + 1, n - 1))
{
  (void)q;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(x_is_zero, p, i))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i].x = 0;
    i = i + 1;
  }
}
