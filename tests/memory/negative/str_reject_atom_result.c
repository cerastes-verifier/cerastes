// expect: rejected cerastes-string @ L11
// mode: c23, c++20
// twin: tests/memory/str_strlen_index.c
// Pins: 0075 item 3 and "Not built" (M8): a string atom on a result (strdup's shape): only a parameter has one
// Pre-registered from record 0075 item 3 (Part B), before any run: rejected cerastes-string at the marked line
#include <cerastes.h>
#include <stddef.h>

const char *dup(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(r))  // <- here
{
  return s;
}
