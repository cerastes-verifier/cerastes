// expect: error precondition @ L16
// mode: c23, c++20
// twin: tests/annotations/seq_callee_requires_row.c
// Pins: 0074 items 4 and 5 (record 0062 item 7): the callee's `requires` row at an application in a `requires` is reported at the clause, although the application's default value would make the clause true (`nonempty_only(empty)` has length 0)
// Pre-registered from audit A (SF3, auditor-report-3, probe p/h2_guard_dummy.c r1), before any run: one error `precondition` at the marked line, in both modes; the row is the same one that the positive twin proves held
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE cerastes_seq(int) nonempty_only(cerastes_seq(int) s)
    CERASTES_REQUIRES(cerastes_seq_len(s) > 0)
{
  return s;
}

void in_requires(int x)
    CERASTES_REQUIRES(cerastes_seq_len(nonempty_only(cerastes_seq_empty(int))) == 0)  // <- here
{
  (void)x;
}
