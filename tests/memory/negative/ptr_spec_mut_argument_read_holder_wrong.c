// expect: error permission @ L24
// mode: c23, c++20
// twin: tests/memory/ptr_spec_argument_constant_first.c
// Pins: record 0067 item 10: closes the S55 survivor groups "amount-raised of the wildcard rows" of a callee's quantified clause at an offset (ptr_spec_argument_constant_first_wrong.c's rows 210 and 211): the caller holds only a read fraction of [1, 3) and knows the cells are non-negative, so the wildcard rows and the value row of the callee's `forall` hold and ONLY the callee's `reads_range(p, n)` atom fails, for element 0 (permission at the call; the `forall` rows map to `precondition`, so a row that asked for write permission would add a precondition error)
// Pre-registered from record 0067 item 10, before any run: one `permission` at the call in both modes
#include <cerastes.h>

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

int second(const int *p, [[maybe_unused]] int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 2 <= n && cerastes_forall(nonneg, 1 + p, n - 1))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r >= 0)
{
  return p[1];
}

int caller(const int *p)
    CERASTES_REQUIRES(cerastes_reads_range(p + 1, 2) && cerastes_forall(nonneg, p + 1, 2))
    CERASTES_ENSURES(r, cerastes_reads_range(p + 1, 2))
{
  return second(p, 3);  // <- here
}
