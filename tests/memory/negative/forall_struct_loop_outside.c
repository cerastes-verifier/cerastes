// expect: error permission @ L25
// expect: error out-of-bounds @ L25
// mode: c23, c++20
// twin: tests/memory/forall_struct_loop_fill.c
// Pins: 0082 item 4 (F1b), question 254: the invariant reads v[3].x of a 3-element local array of structures: the framing row (permission) and the bound row (out-of-bounds) both report it; the flag row takes the bound in its antecedent and adds nothing
// Pre-registered from record 0061 item 9 and record 0082 item 4 (F1b), before the code (two errors, as negative/forall_invariant_outside_array.c)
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

int outside(void)
    CERASTES_ENSURES(r, r == 0)
{
  struct P v[3] = {{0, 0}, {0, 0}, {0, 0}};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && cerastes_forall(x_is_zero, v, 4))  // <- here
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i = i + 1;
  }
  return v[0].y;
}
