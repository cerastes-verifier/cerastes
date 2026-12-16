// expect: rejected cerastes-unsupported_annotation @ L12
// expect: rejected cerastes-string @ L13
// mode: c23
// c-only: restrict is a C keyword; C++ has no restrict
// twin: tests/memory/str_strlen_index.c
// Pins: 0075 item 3 (A9, tag string, home M8): a restrict parameter that holds the atom (the existing restrict refusal of record 0064 item 19 is on another line, listed)
// Pre-registered from record 0075 (Part B), after Audit B (auditor-report-3 should-fix 2; probes p/r1_guarded.c, p/r2_calls.c, p/r3_assigned.c), probed on frozen/b1: rejected with the tag and line of the probe
#include <cerastes.h>
#include <stddef.h>


void f(const char *restrict s)  // <- here
    CERASTES_REQUIRES(cerastes_string(s))  // <- here
{
  (void)s;
}
