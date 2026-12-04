// expect: error check @ L20
// mode: c23, c++20
// twin: tests/memory/ptr_spec_global_const_offset.c
// Pins: 0065 item 7's paragraph on a global array plus a constant (question 510): the sum of one element over `g + 1` is g[1] = 2; the check says -1, g[0], the first element of `g` itself without the offset (the unshifted `sum_to(g, 1) == -1` verifies); the check fails. Kills a lowering that drops the constant from the application's base (the false claim would verify). Re-read after the fifth end-to-end probe (question 160, no row changed): the earlier `sum_to(g + 1, 3) == 4` failed for the wrong reason (a three-element sum is unprovable in one step on any base, so it would fail even without the offset); a one-element sum is provable, so only the offset can make this check fail
// Pre-registered from record 0065 item 7's paragraph (question 510), before any run: check at the check. UNSURE: one error only
#include <cerastes.h>

CERASTES_PURE long long sum_to(const int *a, int n)
    CERASTES_REQUIRES(0 <= n && cerastes_reads_range(a, n))
    CERASTES_ENSURES(r, -2147483648LL * n <= r && r <= 2147483647LL * n)
    CERASTES_DECREASES(n)
{
  return n == 0 ? 0 : sum_to(a, n - 1) + a[n - 1];
}

static int g[4] = {-1, 2, 3, 4};

int main(void)
{
  CERASTES_CHECK(sum_to(g + 1, 1) == -1);  // <- here
  return g[0] + 1;
}
