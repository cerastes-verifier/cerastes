// expect: error check @ L19
// mode: c23, c++20
// twin: tests/memory/ptr_spec_apply_offset_check.c
// Pins: 0065 item 10 (off-by-one twin): `sum_to(a + 1, 1)` is a[1] = 2, not a[0] = 1: the application's interval is at the offset
// Pre-registered from record 0065 items 8 to 10 (Part C, session 2 draft), before any run: one check at the check
#include <cerastes.h>

CERASTES_PURE long long sum_to(const int *a, int n)
    CERASTES_REQUIRES(0 <= n && cerastes_reads_range(a, n))
    CERASTES_ENSURES(r, -2147483648LL * n <= r && r <= 2147483647LL * n)
    CERASTES_DECREASES(n)
{
  return n == 0 ? 0 : sum_to(a, n - 1) + a[n - 1];
}

int use(void)
{
  int a[3] = {1, 2, 3};
  CERASTES_CHECK(sum_to(a + 1, 1) == 1);  // <- here
  return a[0];
}
