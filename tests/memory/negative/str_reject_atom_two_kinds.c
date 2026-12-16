// expect: rejected cerastes-string @ L10
// mode: c23, c++20
// twin: tests/memory/str_strlen_index.c
// Pins: 0075 item 3 (A9, tag string, home M8): one atom per parameter: cerastes_string(s) beside cerastes_owns_string(s)
// Pre-registered from record 0075 item 3 (Part B), before any run: rejected cerastes-string at the marked line
#include <cerastes.h>
#include <stddef.h>

size_t f(char *s)
    CERASTES_REQUIRES(cerastes_string(s) && cerastes_owns_string(s))  // <- here
{
  (void)s;
  return 0;
}
