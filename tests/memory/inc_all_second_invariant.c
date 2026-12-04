// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 14 (D3, session 4): the SECOND invariant form of the tutorial's in-place loop ALONE: `cerastes_forall(unchanged_from, a, n, i)` with `a[k] == cerastes_old(a[k])` for `k >= i` (the elements the loop has not reached still hold their entry values), in a loop that writes only below `i + 1` (`a[i] = 0` then `i = i + 1`): preserved because the write at `a[i]` leaves `k >= i + 1`. The twin that also writes `a[i + 1]`: negative/inc_all_second_invariant_wrong.c
// Pre-registered from record 0065 item 14 and spike S52 (d), before any run in this file: verifies
#include <cerastes.h>

CERASTES_PURE bool unchanged_from(int k, const int *a, int n, int i)
{
  return !(i <= k && k < n) || a[k] == cerastes_old(a[k]);
}

void clear_all(int *a, int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n >= 0)
    CERASTES_ENSURES(cerastes_owns_range(a, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(unchanged_from, a, n, i))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    a[i] = 0;
    i = i + 1;
  }
}
