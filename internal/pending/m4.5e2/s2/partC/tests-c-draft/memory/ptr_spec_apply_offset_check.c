// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 10: a `pure` function that reads through its pointer argument, applied at `a + 1` and `&a[2]` in a check: the read class's interval moves with the offset (`sum_to(a + 1, 1)` is a[1], not a[0])
// Pre-registered from record 0065 items 8 to 10 (Part C, session 2 draft), before any run: verifies (the sums of one element, like pure_check_local_array.c; the two-element sum is only compared with itself)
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
  CERASTES_CHECK(sum_to(a + 1, 1) == 2);
  CERASTES_CHECK(sum_to(&a[2], 1) == 3);
  CERASTES_CHECK(sum_to(a + 1, 2) == sum_to(a + 1, 2));
  return a[0];
}
