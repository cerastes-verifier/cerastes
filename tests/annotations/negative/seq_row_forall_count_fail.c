// expect: error out-of-bounds @ L17
// mode: c23, c++20
// twin: tests/annotations/seq_rows_in_indices.c
// Pins: 0074 items 3, 5 and 6: the row of `_take` in a quantifier's count (the length in a cast to `int` plus one), at the check
// Pre-registered from audit A (SF3, auditor-report-3, probe p/b1_forall_check.c u4), before any run: one error `out-of-bounds` at the marked line, in both modes; the row is the same one that the positive twin proves held
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool ge(int k, const int *a, int n, int lo)
{
  return !(0 <= k && k < n) || a[k] >= lo;
}

int forall_count(const int *a)
    CERASTES_REQUIRES(cerastes_reads_range(a, 3) && cerastes_forall(ge, a, 3, 0))
{
  CERASTES_CHECK(cerastes_forall(ge, a, (int)cerastes_seq_len(cerastes_seq_take(cerastes_seq_of(int, 1, 2), 5)) + 1, 0));  // <- here
  return a[0];
}
