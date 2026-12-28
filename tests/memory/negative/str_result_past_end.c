// expect: error postcondition @ L13
// mode: c23, c++20
// twin: tests/memory/str_result_tail.c
// Pins: record 0078 item 12: the result can stand one past the terminator (i == strlen(s)): the ordering `r <= s + cerastes_strlen(s)` fails
// Pre-registered from record 0078 item 12 (Part S, draft 3 and the record's final text), before any run of the built code: postcondition at the return; UNSURE: the pointer arithmetic `s + i + 1` past the range is not itself a row
#include <cerastes.h>
#include <stddef.h>

const char *past(const char *s, size_t i)
    CERASTES_REQUIRES(cerastes_string(s) && i <= cerastes_strlen(s))
    CERASTES_ENSURES(r, cerastes_string(s) && s <= r && r <= s + cerastes_strlen(s) && cerastes_string(r))
{
  return s + i + 1;  // <- here
}
