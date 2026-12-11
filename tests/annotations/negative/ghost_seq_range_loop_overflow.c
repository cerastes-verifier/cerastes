// expect: error conversion @ L23
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/ghost_seq_range_after_loop.c
// Pins: 0074 items 4 and 5 (Audit G should-fix 2): the twin of ghost_seq_range_after_loop.c: the loop appends `cerastes_seq_of(signed char, 200)`, an element outside `signed char`: the `conversion` row of `_of` fails at the ghost assignment's line
// Pre-registered from Audit G (auditor-report-2.md, finding 2), before any run: one error, `conversion` at the marked line (the auditor's suggested pin). UNSURE: the automatic `sq_in` invariant is also not preserved by the appended element; if Silicon reports it too, that is a report to the orchestrator, not a correction
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE int first_or_zero(cerastes_seq(signed char) s)
{
  return cerastes_seq_len(s) == 0 ? 0 : (int)cerastes_seq_at(s, 0);
}

int keep_range(int n)
    CERASTES_REQUIRES(0 <= n && n < 100)
{
  int i = 0;
  CERASTES_GHOST(cerastes_seq(signed char) s = cerastes_seq_empty(signed char));
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    CERASTES_GHOST(s = cerastes_seq_concat(s, cerastes_seq_of(signed char, 200)));  // <- here
    i = i + 1;
  }
  CERASTES_CHECK(first_or_zero(s) <= 127);
  return i;
}
