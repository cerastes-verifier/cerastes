// expect: error uninitialized @ L26
// expect: error uninitialized @ L38
// mode: c23, c++20
// twin: tests/memory/forall_struct_check_writes.c
// Pins: 0061 items 9 and 10, 0082 item 4 (F1b): two reads of one member in two clauses, the second over a wider range whose elements have no value: the rows of the first hold (a[0].x is written), so only the rows of the second report it, in two `check`s and in two loop invariants; rows of the second read written over the first read's conditions would verify both
// Pre-registered from record 0061 items 9 and 10 and the Audit BL re-read (auditor-report-5, blocking 2; auditor-bl/c/two.c and twoloop.c), before any run of this file
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

CERASTES_PURE bool any_x(int k, const struct P *p, int m)
{
  return !(0 <= k && k < m) || p[k].x > 0 || p[k].x <= 0;
}

int checks(void)
    CERASTES_ENSURES(r, r == 0)
{
  struct P a[3];
  a[0].x = 0;
  CERASTES_CHECK(cerastes_forall(any_x, a, 1));
  CERASTES_CHECK(cerastes_forall(any_x, a, 3));  // <- here
  return a[0].x;
}

int invariants(void)
    CERASTES_ENSURES(r, r == 0)
{
  struct P a[3];
  a[0].x = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2)
  CERASTES_INVARIANT(cerastes_forall(any_x, a, 1))
  CERASTES_INVARIANT(cerastes_forall(any_x, a, 3))  // <- here
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    i = i + 1;
  }
  return a[0].x;
}
