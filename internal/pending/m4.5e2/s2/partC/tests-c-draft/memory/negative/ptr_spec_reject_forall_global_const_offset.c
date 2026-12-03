// expect: rejected cerastes-unsupported_expression @ L27
// expect: rejected cerastes-unsupported_expression @ L34
// mode: c23, c++20
// twin: tests/memory/ptr_spec_forall_offset_check.c
// Pins: 0065 item 10 (OPEN, edg-backend report 5 Q4): a global array plus a CONSTANT (`g + 1`) in a check is an address constant the front end folds; `annotation_position()` refuses folded constants, so only a variable offset (`g + n`) is accepted (probes a27b, a35: built)
// Pre-registered from record 0065 items 8 to 10 (Part C, session 2 draft), before any run: rejected at each marked line (edg-backend report 5 probe a27 (gate open)) UNSURE: DEPENDS ON Q4: if the orchestrator says the constant form is accepted, the two functions become positives (a global array with a constant offset in a check)
#include <cerastes.h>

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

CERASTES_PURE long long sum_to(const int *a, int n)
    CERASTES_REQUIRES(0 <= n && cerastes_reads_range(a, n))
    CERASTES_ENSURES(r, -2147483648LL * n <= r && r <= 2147483647LL * n)
    CERASTES_DECREASES(n)
{
  return n == 0 ? 0 : sum_to(a, n - 1) + a[n - 1];
}

int g[8];

int f_forall(int n)
    CERASTES_REQUIRES(n > 3)
{
  CERASTES_CHECK(cerastes_forall(nonneg, g + 1, 3));  // <- here
  return 0;
}

int f_apply(int n)
    CERASTES_REQUIRES(n > 3)
{
  CERASTES_CHECK(sum_to(g + 1, 3) == sum_to(g + 1, 3));  // <- here
  return 0;
}
