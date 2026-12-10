// expect: error out-of-bounds @ L12
// mode: c23, c++20
// twin: tests/annotations/seq_rows_in_indices.c
// Pins: 0074 items 3, 5 and 6: the row of `_take` in the length that is an array element's index (the length is exact as an index: no `conversion` row), at the check
// Pre-registered from audit A (SF3, auditor-report-3, probe p/a8_idx_check.c u1), before any run: one error `out-of-bounds` at the marked line, in both modes; the row is the same one that the positive twin proves held
#include <cerastes.h>
#include <stddef.h>

int index_by_length(const int *a)
    CERASTES_REQUIRES(cerastes_reads_range(a, 3) && a[2] == 0)
{
  CERASTES_CHECK(a[cerastes_seq_len(cerastes_seq_take(cerastes_seq_of(int, 1, 2), 5))] == 0);  // <- here
  return 0;
}
