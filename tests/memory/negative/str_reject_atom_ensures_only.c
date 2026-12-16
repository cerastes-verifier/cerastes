// expect: rejected cerastes-string @ L10
// mode: c23, c++20
// twin: tests/memory/str_strlen_index.c
// Pins: 0075 item 3 and "Not built" (M8): an atom in an ensures that the requires does not hold
// Pre-registered from record 0075 item 3 (Part B), before any run: rejected cerastes-string at the marked line
#include <cerastes.h>
#include <stddef.h>

size_t f(const char *s)
    CERASTES_ENSURES(r, cerastes_string(s))  // <- here
{
  (void)s;
  return 0;
}
