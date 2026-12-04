// expect: error check @ L20
// expect: error check @ L32
// mode: c23, c++20
// twin: tests/memory/ptr_spec_check_base_offsets.c
// Pins: 0065 item 10 (off-by-one twin): `sum_to(a + 1, 1)` is a[1] = 2, not a[0] = 1: the application's interval is at the offset (check position); `use_tail` is the same in the CONTRACT position: tail_sum's ensures gives `sum_to(&a[1], 1)` (element 1) and the caller's check claims the sum of element 0
// Pre-registered from record 0065 item 10 (Part C), before any run: one check at each check line. UNSURE: the second function (the contract position): whether the substituted application of the bodiless callee's ensures is the fact the check compares against (the same shape as the positive's use_tail)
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

long long tail_sum(const int *a, int n)
    CERASTES_REQUIRES(1 <= n && cerastes_reads_range(a, n))
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && r == sum_to(&a[1], n - 1));

int use_tail(void)
{
  int a[3] = {1, 2, 3};
  long long t = tail_sum(a, 2);
  CERASTES_CHECK(t == sum_to(a, 1));  // <- here
  (void)t;
  return a[0];
}
