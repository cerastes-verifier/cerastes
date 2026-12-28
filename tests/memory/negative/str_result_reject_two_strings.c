// expect: rejected cerastes-string @ L11
// mode: c23, c++20
// twin: tests/memory/str_result_tail.c
// Pins: record 0078 item 12: two string parameters ordered in one chain: whose rest is the result's string
// Pre-registered from record 0078 item 12 (Part S, draft 3 and the record's final text), before any run of the built code: rejected cerastes-string at the `ensures`
#include <cerastes.h>
#include <stddef.h>

const char *f(const char *s, const char *t)
    CERASTES_REQUIRES(cerastes_string(s) && cerastes_string(t))
    CERASTES_ENSURES(r, cerastes_string(s) && cerastes_string(t) && s <= r && r <= s + cerastes_strlen(s) && t <= r && r <= t + cerastes_strlen(t) && cerastes_string(r))  // <- here
{
  (void)t;
  return s;
}
