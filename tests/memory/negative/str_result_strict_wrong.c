// expect: error postcondition @ L14
// expect: error postcondition @ L21
// mode: c23, c++20
// twin: tests/memory/str_result_order_strict.c
// Pins: record 0078 item 12: a strict bound is checked: a result that can be the terminator against `r < s + cerastes_strlen(s)`, and `s` itself against `r > s`
// Pre-registered from record 0078 item 12 (Part S, draft 3 and the record's final text), before any run of the built code: postcondition at both returns
#include <cerastes.h>
#include <stddef.h>

const char *upper(const char *s, size_t i)
    CERASTES_REQUIRES(cerastes_string(s) && i <= cerastes_strlen(s))
    CERASTES_ENSURES(r, cerastes_string(s) && s <= r && r < s + cerastes_strlen(s) && cerastes_string(r))
{
  return s + i;  // <- here
}

const char *lower(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s) && r > s && r <= s + cerastes_strlen(s) && cerastes_string(r))
{
  return s;  // <- here
}
