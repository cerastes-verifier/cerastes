// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0082 item 2 (F1b): a `const` automatic array of structures takes a quantifier over members in a check and in a loop invariant, as a `const` array of scalars does (it is not a read-only block: its members are locals of this function)
// Pre-registered from record 0082 item 2, before any run of this file: verifies
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

CERASTES_PURE bool x_pos(int i, const struct P *p, int n)
{
  return !(0 <= i && i < n) || p[i].x > 0;
}

int sum_two(void)
    CERASTES_ENSURES(r, r == 0)
{
  const struct P v[4] = {{1, 1}, {2, 2}, {3, 3}, {4, 4}};
  CERASTES_CHECK(cerastes_forall(x_pos, v, 4));
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4 && cerastes_forall(x_pos, v, 4))
  CERASTES_DECREASES(4 - i)
  while (i < 4) {
    i = i + 1;
  }
  CERASTES_CHECK(v[3].x > 0);
  return v[0].x - v[0].y;
}
