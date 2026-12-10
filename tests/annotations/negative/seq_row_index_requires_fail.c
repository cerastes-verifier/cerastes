// expect: error out-of-bounds @ L10
// mode: c23, c++20
// twin: tests/annotations/seq_rows_in_indices.c
// Pins: 0074 items 3 and 5: the row of `_at` inside an array element's index in a `requires`, at the clause (index 7 of a two-element sequence)
// Pre-registered from audit A (SF3, auditor-report-3, probe p/a8_idx_requires.c), before any run: one error `out-of-bounds` at the marked line, in both modes; the row is the same one that the positive twin proves held
#include <cerastes.h>
#include <stddef.h>

int index_in_requires(const int *a)
    CERASTES_REQUIRES(cerastes_reads_range(a, 3) && a[cerastes_seq_at(cerastes_seq_of(int, 0, 1), 7)] == 0)  // <- here
{
  return a[0];
}
