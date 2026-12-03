// expect: error check @ L16
// mode: c23, c++20
// twin: tests/memory/ptr_spec_forall_offset_check.c
// Pins: 0065 item 10: element 1 of the local array is negative and the quantified check starts at `&a[1]`
// Pre-registered from record 0065 items 8 to 10 (Part C, session 2 draft), before any run: one check at the check
#include <cerastes.h>

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

int use(void)
{
  int a[4] = {1, -2, 3, 4};
  CERASTES_CHECK(cerastes_forall(nonneg, &a[1], 3));  // <- here
  return a[0];
}
