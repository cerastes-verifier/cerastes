// expect: error out-of-bounds @ L13
// mode: c23, c++20
// twin: tests/annotations/seq_rows_in_measures.c
// Pins: 0074 items 3 and 5: the row of `_at` in a loop's measure, at the `decreases` line (index 4 of a two-element sequence)
// Pre-registered from audit A (SF3, auditor-report-3, probe p/a3_loop.c), before any run: one error `out-of-bounds` at the marked line, in both modes; the row is the same one that the positive twin proves held
#include <cerastes.h>
#include <stddef.h>

int loop_measure_at(void)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i + cerastes_seq_at(cerastes_seq_of(int, 1, 2), 4))  // <- here
  while (i < 3) {
    i = i + 1;
  }
  return i;
}
