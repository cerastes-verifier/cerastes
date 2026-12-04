// expect: error uninitialized @ L20
// expect: error uninitialized @ L30
// mode: c23, c++20
// twin: tests/memory/ptr_spec_check_offset_forall.c
// Pins: 0065 item 10 (audit round C-c, T2): the flag row of a quantifier at an offset in a `check`: the interval's own cells must be initialized, so an uninitialized last cell (`a[3]`) and an uninitialized first cell (`a[1]`) are each reported as `uninitialized` at the check (cell 0, outside the interval, is not: see the positive's `uninit_below`)
// Pre-registered from the auditor's probe a6_check_pos of round C-c, before any run in this file: one `uninitialized` error each (f_last at L13 and f_first at L15 there: both modes)
#include <cerastes.h>

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

int last_cell(void)
{
  int a[4];
  a[0] = 0;
  a[1] = 1;
  a[2] = 2;
  CERASTES_CHECK(cerastes_forall(nonneg, a + 1, 3));  // <- here
  return a[1];
}

int first_cell(void)
{
  int a[4];
  a[0] = 0;
  a[2] = 2;
  a[3] = 3;
  CERASTES_CHECK(cerastes_forall(nonneg, a + 1, 3));  // <- here
  return a[0];
}
