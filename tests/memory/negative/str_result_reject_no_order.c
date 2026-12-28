// expect: rejected cerastes-string @ L11
// mode: c23, c++20
// twin: tests/memory/str_result_tail.c
// Pins: record 0078 item 12: the atom on the result with no ordering against a string parameter (`str_reject_atom_result.c`'s shape with the parameter's atom)
// Pre-registered from record 0078 item 12 (Part S, draft 3 and the record's final text), before any run of the built code: rejected cerastes-string at the `ensures`
#include <cerastes.h>
#include <stddef.h>

const char *f(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s) && cerastes_string(r))  // <- here
{
  return s;
}
