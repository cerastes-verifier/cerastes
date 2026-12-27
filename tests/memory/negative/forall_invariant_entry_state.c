// expect: error permission @ L18
// mode: c23, c++20
// twin: tests/memory/forall_fill_range.c
// Pins: 0061 item 9, 0082 item 11: on entry `i` is 5, so the invariant reads `b[0..5)` with `b` held for 2 elements. The entry row has to stand at the loop: above `i = 5`, where `i` is 0, it would read nothing and this file would verify (the lint cannot see the state a framing row stands in)
#include <cerastes.h>

CERASTES_PURE bool zero_at(int k, const int *p, int m)
{
  return !(0 <= k && k < m) || p[k] == 0;
}

int once(int *b)
    CERASTES_REQUIRES(cerastes_owns_range(b, 2) && b[0] == 0 && b[1] == 0)
    CERASTES_ENSURES(cerastes_owns_range(b, 2))
{
  int i = 0;
  i = 5;
  CERASTES_INVARIANT(0 <= i && i <= 5 && cerastes_forall(zero_at, b, i))  // <- here
  CERASTES_DECREASES(i)
  while (i != 0) {
    i = 0;
  }
  return i;
}
