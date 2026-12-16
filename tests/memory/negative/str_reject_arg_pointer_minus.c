// expect: rejected cerastes-string @ L17
// mode: c23, c++20
// twin: tests/memory/str_call_array.c
// Pins: 0075 item 6 (C5, tag string, home M8): `q - 1` of a pointer local as a string argument: not a position inside a string cerastes can name
// Pre-registered from record 0075 (Part B), after Audit B (auditor-report-3 should-fix 2; probes p/r1_guarded.c, p/r2_calls.c, p/r3_assigned.c), probed on frozen/b1: rejected with the tag and line of the probe
#include <cerastes.h>
#include <stddef.h>

size_t my_strlen(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s) && r == cerastes_strlen(s));

size_t f(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
{
  const char *q = s + 1;
  return my_strlen(q - 1);  // <- here
}
