// expect: rejected cerastes-string @ L11
// mode: c23, c++20
// twin: tests/memory/str_result_tail.c
// Pins: record 0078 item 12: `cerastes_strlen(r)` to the left of the atom that gives the result its string
// Pre-registered from record 0078 item 12 (Part S, draft 3 and the record's final text), before any run of the built code: rejected cerastes-string at the `ensures`; UNSURE: the order within the chain
#include <cerastes.h>
#include <stddef.h>

const char *tail(const char *s, size_t i)
    CERASTES_REQUIRES(cerastes_string(s) && i <= cerastes_strlen(s))
    CERASTES_ENSURES(r, cerastes_string(s) && s <= r && r <= s + cerastes_strlen(s) && cerastes_strlen(r) == cerastes_strlen(s) - i && cerastes_string(r))  // <- here
{
  return s + i;
}
