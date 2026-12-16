// expect: rejected cerastes-string @ L16
// mode: c23
// c-only: an array compound literal is a C feature (in C++ the existing unsupported_expression refusal, a GNU extension, is at the same line)
// twin: tests/memory/str_call_array.c
// Pins: 0075 item 6 (C5, tag string, home M8): a compound literal as a string argument (C only; in C++ it is the existing unsupported_expression refusal at the same line)
// Pre-registered from record 0075 (Part B), after Audit B (auditor-report-3 should-fix 2; probes p/r1_guarded.c, p/r2_calls.c, p/r3_assigned.c), probed on frozen/b1: rejected with the tag and line of the probe
#include <cerastes.h>
#include <stddef.h>

size_t my_strlen(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s) && r == cerastes_strlen(s));

size_t f(void)
{
  return my_strlen((char[]){'a', 0});  // <- here
}
