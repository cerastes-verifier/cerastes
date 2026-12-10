// expect: error out-of-bounds @ L11
// mode: c23, c++20
// twin: tests/annotations/seq_rows_in_measures.c
// Pins: 0074 items 3 and 5: the row of `_drop` in an ordinary function's measure, at the `decreases` line (a count past the end of a one-element sequence)
// Pre-registered from audit A (SF3, auditor-report-3, probe p/a3_measure_fn.c), before any run: one error `out-of-bounds` at the marked line, in both modes; the row is the same one that the positive twin proves held
#include <cerastes.h>
#include <stddef.h>

int fm_drop(int n)
    CERASTES_REQUIRES(n >= 0)
    CERASTES_DECREASES(cerastes_seq_len(cerastes_seq_drop(cerastes_seq_of(int, 1), 5)))  // <- here
{
  return n;
}
