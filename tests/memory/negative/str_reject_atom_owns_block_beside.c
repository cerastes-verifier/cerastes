// expect: rejected cerastes-string @ L12
// expect: rejected cerastes-unsupported_annotation @ L12
// mode: c23, c++20
// twin: tests/memory/str_upcase.c
// Pins: 0075 item 3 (A9, tag string, home M8): another atom (cerastes_owns_block) on the parameter that holds the owned string atom
// Pre-registered from record 0075 (Part B), after Audit B (auditor-report-3 should-fix 2; probes p/r1_guarded.c, p/r2_calls.c, p/r3_assigned.c), probed on frozen/b1: rejected with the tag and line of the probe
#include <cerastes.h>
#include <stddef.h>


void f(char *s)
    CERASTES_REQUIRES(cerastes_owns_string(s) && cerastes_owns_block(s))  // <- here
{
  (void)s;
}
