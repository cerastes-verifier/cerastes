// expect: error conversion @ L12
// mode: c23, c++20
// twin: tests/annotations/seq_of_conversion_positions.c
// Pins: 0074 item 4: the element conversion row of `_of` in a loop invariant, at the invariant
// Pre-registered from audit A (SF3, auditor-report-3, probe p/h1_of_conv_positions.c l1), before any run: one error `conversion` at the marked line, in both modes; the row is the same one that the positive twin proves held
#include <cerastes.h>
#include <stddef.h>

int in_invariant(int x)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && cerastes_seq_at(cerastes_seq_of(signed char, x), 0) == x)  // <- here
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i = i + 1;
  }
  return i;
}
