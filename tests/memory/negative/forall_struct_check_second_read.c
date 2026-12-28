// expect: error uninitialized @ L25
// expect: error uninitialized @ L36
// mode: c23, c++20
// twin: tests/memory/forall_struct_check_writes.c
// Pins: 0061 item 10, 0082 item 4 (F1b): two reads of one member in one clause, the second under another guard (`k != 0`) over elements that have no value: the rows of the FIRST read hold (a[0].x is written), so only the rows of the second report it, in a `check` and in a loop invariant; a lowering that wrote a member's rows once per clause would verify both
// Pre-registered from record 0061 items 9 and 10 and Audit BL B1 (auditor-bl/c/one.c), before any run of this file
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

CERASTES_PURE bool two(int k, const struct P *p, int m)
{
  return !(0 <= k && k < m) || (k == 0 ? p[k].x == 0 : p[k].x * 0 == 0);
}

int checked(void)
    CERASTES_ENSURES(r, r == 0)
{
  struct P a[3];
  a[0].x = 0;
  CERASTES_CHECK(cerastes_forall(two, a, 3));  // <- here
  return a[0].x;
}

int looped(void)
    CERASTES_ENSURES(r, r == 0)
{
  struct P a[3];
  a[0].x = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2)
  CERASTES_INVARIANT(cerastes_forall(two, a, 3))  // <- here
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    i = i + 1;
  }
  return a[0].x;
}
