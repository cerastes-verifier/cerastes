// expect: error conversion @ L11
// mode: c23, c++20
// twin: tests/annotations/seq_of_conversion_positions.c
// Pins: 0074 item 4: the element conversion row of `_of` in a `check`, at the check
// Pre-registered from audit A (SF3, auditor-report-3, probe p/h1_of_conv_positions.c c1), before any run: one error `conversion` at the marked line, in both modes; the row is the same one that the positive twin proves held
#include <cerastes.h>
#include <stddef.h>

void in_check(int x)
{
  CERASTES_CHECK(cerastes_seq_at(cerastes_seq_of(signed char, x), 0) == x);  // <- here
}
