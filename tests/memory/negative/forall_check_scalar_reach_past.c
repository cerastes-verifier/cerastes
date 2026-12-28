// expect: error out-of-bounds @ L20
// mode: c23, c++20
// twin: tests/memory/forall_check_scalar_reach.c
// Pins: 0082 item 4 (F1b), 0061 item 10: the range of the `check` names one element more than the array has: one `out-of-bounds` (the bound row of the first read; the second read's row has the same trigger term and follows from it)
// Pre-registered from record 0061 item 10 and record 0082 item 4, before any run of this file
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool five_or_nonneg(int k, const int *a, int m)
{
  return !(0 <= k && k < m) || a[k] == 5 || a[k] >= 0;
}

int local_scalar(void)
    CERASTES_ENSURES(r, r == 0)
{
  int a[2];
  a[0] = 1;
  a[1] = 5;
  CERASTES_CHECK(cerastes_forall(five_or_nonneg, a, 3));  // <- here
  return a[0] - 1;
}
