// expect: error out-of-bounds @ L12
// expect: error postcondition @ L14
// mode: c23, c++20
// twin: tests/annotations/seq_rows_in_indices.c
// Pins: 0074 items 3 and 5: the row of `_at` inside an array element's index in an `ensures`, at the clause; the clause that failed is also the function's postcondition at its `return` (a wrong program shows a second `postcondition` beside its row, audit note 9), so both are expected
// Pre-registered from audit A (SF3, auditor-report-3, probe p/a9_idx_ensures.c), before any run: one error `out-of-bounds` at the marked line, in both modes; the row is the same one that the positive twin proves held
#include <cerastes.h>
#include <stddef.h>

int index_in_ensures(const int *a)
    CERASTES_REQUIRES(cerastes_reads_range(a, 3))
    CERASTES_ENSURES(r, r == a[cerastes_seq_at(cerastes_seq_of(int, 0, 1), 7)])  // <- here
{
  return a[0];
}
