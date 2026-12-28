// expect: error check @ L25
// expect: error invariant-entry @ L34
// expect: error out-of-bounds @ L46
// mode: c23, c++20
// twin: tests/memory/forall_struct_const_local.c
// Pins: 0082 item 2 (F1b): over a `const` automatic array of structures, `false_check` claims every x is positive with one that is 0 (check); `false_entry` claims the same in a loop invariant (invariant-entry alone: the loop writes nothing); `past` names one element more than the array has (out-of-bounds)
// Pre-registered from record 0061 items 9 and 10 and record 0082 item 4 (F1b), before any run of this file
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

int false_check(void)
    CERASTES_ENSURES(r, r == 0)
{
  const struct P v[4] = {{1, 1}, {2, 2}, {0, 3}, {4, 4}};
  CERASTES_CHECK(cerastes_forall(x_pos, v, 4));  // <- here
  return v[0].x - v[0].y;
}

int false_entry(void)
    CERASTES_ENSURES(r, r == 0)
{
  const struct P v[4] = {{1, 1}, {2, 2}, {0, 3}, {4, 4}};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4 && cerastes_forall(x_pos, v, 4))  // <- here
  CERASTES_DECREASES(4 - i)
  while (i < 4) {
    i = i + 1;
  }
  return v[0].x - v[0].y;
}

int past(void)
    CERASTES_ENSURES(r, r == 0)
{
  const struct P v[2] = {{1, 1}, {2, 2}};
  CERASTES_CHECK(cerastes_forall(x_pos, v, 3));  // <- here
  return v[0].x - v[0].y;
}
