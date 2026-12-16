// expect: rejected cerastes-string @ L18
// mode: c23, c++20
// twin: tests/memory/str_call_pointer_local.c
// Pins: 0075 item 6 (iv) (C5, tag string, home M8): a pointer local declared without an initializer and assigned later has no declared root (record 0065 item 13 ties only a declared one)
// Pre-registered from record 0075 (Part B), after Audit B (auditor-report-3 should-fix 2; probes p/r1_guarded.c, p/r2_calls.c, p/r3_assigned.c), probed on frozen/b1: rejected with the tag and line of the probe
#include <cerastes.h>
#include <stddef.h>

size_t my_strlen(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s) && r == cerastes_strlen(s));

size_t f(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
{
  const char *q;
  q = s;
  return my_strlen(q);  // <- here
}
