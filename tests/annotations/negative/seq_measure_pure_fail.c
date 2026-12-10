// expect: error out-of-bounds @ L10
// mode: c23, c++20
// twin: tests/annotations/seq_rows_in_measures.c
// Pins: 0074 items 3 and 5: the row of `_take` in a `pure` function's measure, at the `decreases` line (the `requires` that bounds it is missing)
// Pre-registered from audit A (SF3, auditor-report-3, probe p/a3_measure.c), before any run: one error `out-of-bounds` at the marked line, in both modes; the row is the same one that the positive twin proves held
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE int m_take(cerastes_seq(int) s)
    CERASTES_DECREASES(cerastes_seq_len(cerastes_seq_take(s, 5)))  // <- here
{
  return 1;
}
