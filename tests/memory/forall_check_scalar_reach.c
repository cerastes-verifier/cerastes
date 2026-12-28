// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0082 item 4 (F1b), 0061 item 10: the reach of a `check`'s rows for a SCALAR element: in `!range || a[k] == 5 || a[k] >= 0` the second read's guard reads memory (`a[k] != 5`), and only that part is left out of its rows, so the range guard stays and no element past the array is asked
// Pre-registered from record 0082 item 4 (the reach, session 3), before any run of this file: verifies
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
  CERASTES_CHECK(cerastes_forall(five_or_nonneg, a, 2));
  return a[0] - 1;
}
