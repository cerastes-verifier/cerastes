// expect: rejected cerastes-string @ L11
// mode: c23, c++20
// twin: tests/memory/str_result_tail.c
// Pins: record 0078 item 12: the ordering's string parameter has a range atom and no string atom
// Pre-registered from record 0078 item 12 (Part S, draft 3 and the record's final text), before any run of the built code: rejected cerastes-string at the `ensures`
#include <cerastes.h>
#include <stddef.h>

const char *f(const char *s)
    CERASTES_REQUIRES(cerastes_reads_range(s, 4) && s[3] == 0)
    CERASTES_ENSURES(r, cerastes_reads_range(s, 4) && s <= r && r <= s + 3 && cerastes_string(r))  // <- here
{
  return s;
}
