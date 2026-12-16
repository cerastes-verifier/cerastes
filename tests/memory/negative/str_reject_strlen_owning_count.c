// expect: rejected cerastes-string @ L10
// mode: c23, c++20
// twin: tests/memory/str_term_positions.c
// Pins: 0075 item 4 (T5, tag string, home M8): cerastes_strlen in the count of owning: a position that reads no memory and opts in nowhere
// Pre-registered from record 0075 (Part B), after Audit B (auditor-report-3 should-fix 2; probes p/r1_guarded.c, p/r2_calls.c, p/r3_assigned.c), probed on frozen/b1: rejected with the tag and line of the probe; Pre-run correction (the orchestrator, question 160): the first form also listed cerastes-internal_inconsistency (an expression with a side effect would be encoded twice) at the line, which the frozen/b1 encoder printed after the refusal; edg-backend-b3 makes the refused term report only its refusal on frozen/b2, so that second expect is dropped
#include <cerastes.h>
#include <stddef.h>


void f(const char *s, char *p CERASTES_OWNING_N(cerastes_strlen(s)))  // <- here
    CERASTES_REQUIRES(cerastes_string(s))
{
  (void)s;
  (void)p;
}
