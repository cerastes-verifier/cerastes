// expect: rejected cerastes-string @ L10
// mode: c23, c++20
// twin: tests/memory/str_strlen_index.c
// Pins: 0075 "Not built" (M8): an atom in a pure function's contract
// Pre-registered from record 0075 item 3 (Part B), before any run: rejected cerastes-string at the marked line
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE size_t plen(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))  // <- here
{
  return 0;
}
