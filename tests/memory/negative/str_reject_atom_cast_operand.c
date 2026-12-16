// expect: rejected cerastes-string @ L11
// mode: c23, c++20
// twin: tests/memory/str_strlen_index.c
// Pins: 0075 item 3 (A3, tag string, home M8): the operand of the atom is a written cast of the parameter, not the parameter as written
// Pre-registered from record 0075 (Part B), after Audit B (auditor-report-3 should-fix 2; probes p/r1_guarded.c, p/r2_calls.c, p/r3_assigned.c), probed on frozen/b1: rejected with the tag and line of the probe
#include <cerastes.h>
#include <stddef.h>


void f(const char *s)
    CERASTES_REQUIRES(cerastes_string((const char *)s))  // <- here
{
  (void)s;
}
