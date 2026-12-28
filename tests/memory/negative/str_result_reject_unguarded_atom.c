// expect: rejected cerastes-string @ L11
// mode: c23, c++20
// twin: tests/memory/str_result_find.c
// Pins: record 0078 item 12: the ordering stands under `r == NULL ||` and the atom beside it does not
// Pre-registered from record 0078 item 12 (Part S, draft 3 and the record's final text), before any run of the built code: rejected cerastes-string at the `ensures`
#include <cerastes.h>
#include <stddef.h>

char *f(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s) && (r == NULL || (s <= r && r <= s + cerastes_strlen(s))) && cerastes_string(r))  // <- here
{
  (void)s;
  return NULL;
}
