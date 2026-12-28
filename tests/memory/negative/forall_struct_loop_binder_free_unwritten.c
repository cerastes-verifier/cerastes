// expect: error uninitialized @ L28
// mode: c23, c++20
// twin: tests/memory/forall_struct_loop_fill.c
// Pins: 0082 item 4 (F1b), 0061 item 9: the read `p[r].y` that the bound variable does not index, in a loop invariant over a local array, of an element that has no value: every read under the binder is of the written member x, so only the flag line of the binder-free read reports it; the claim holds whatever y is (`p[k].x == 0`)
// Pre-registered from record 0061 item 9, record 0082 item 4 and Audit BL S2, before any run of this file
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

CERASTES_PURE bool x_zero_beside_y(int k, const struct P *p, int m, int r)
{
  return !(0 <= k && k < m) || (p[r].y == 0 || p[k].x == 0);
}

int second_y(void)
    CERASTES_ENSURES(r, r == 0)
{
  struct P a[2];
  a[0].x = 0;
  a[0].y = 0;
  a[1].x = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2)
  CERASTES_INVARIANT(cerastes_forall(x_zero_beside_y, a, 2, 1))  // <- here
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    i = i + 1;
  }
  return a[0].x;
}
