// expect: error postcondition @ L13
// mode: c23, c++20
// twin: tests/memory/str_result_order_forms.c
// Pins: record 0078 item 12: beside the ordering spelled `r >= s`, the length claimed for the whole string's result is one short
// Pre-registered from record 0078 item 12 (Part S, draft 3 and the record's final text), before any run of the built code: postcondition at the return
#include <cerastes.h>
#include <stddef.h>

const char *ge_lower(const char *s)
    CERASTES_REQUIRES(cerastes_string(s) && 1 <= cerastes_strlen(s))
    CERASTES_ENSURES(r, cerastes_string(s) && r >= s && r <= s + cerastes_strlen(s) && cerastes_string(r) && cerastes_strlen(r) == cerastes_strlen(s) - 1)
{
  return s;  // <- here
}
