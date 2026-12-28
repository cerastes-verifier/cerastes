// expect: rejected cerastes-string @ L11
// mode: c23, c++20
// twin: tests/memory/str_result_tail.c
// Pins: record 0078 item 12: `cerastes_strlen(r)` with no atom on the result
// Pre-registered from record 0078 item 12 (Part S, draft 3 and the record's final text), before any run of the built code: rejected cerastes-string at the `ensures` (today's `cerastes_strlen` of a result)
#include <cerastes.h>
#include <stddef.h>

const char *f(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s) && s <= r && r <= s + cerastes_strlen(s) && cerastes_strlen(r) == 0)  // <- here
{
  return s;
}
