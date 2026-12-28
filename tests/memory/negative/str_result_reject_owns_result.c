// expect: rejected cerastes-string @ L11
// mode: c23, c++20
// twin: tests/memory/str_result_tail.c
// Pins: record 0078 item 12: `cerastes_owns_string` on a result (only `cerastes_string` states no permission)
// Pre-registered from record 0078 item 12 (Part S, draft 3 and the record's final text), before any run of the built code: rejected cerastes-string at the `ensures`
#include <cerastes.h>
#include <stddef.h>

char *f(char *s)
    CERASTES_REQUIRES(cerastes_owns_string(s))
    CERASTES_ENSURES(r, cerastes_owns_string(s) && s <= r && r <= s + cerastes_strlen(s) && cerastes_owns_string(r))  // <- here
{
  return s;
}
