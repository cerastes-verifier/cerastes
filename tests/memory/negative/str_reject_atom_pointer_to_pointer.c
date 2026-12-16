// expect: rejected cerastes-string @ L10
// mode: c23, c++20
// twin: tests/memory/str_strlen_index.c
// Pins: 0075 "Not built" (M8): a string behind a pointer in memory: cerastes_string(*pp)
// Pre-registered from record 0075 item 3 (Part B), before any run: rejected cerastes-string at the marked line
#include <cerastes.h>
#include <stddef.h>

size_t f(const char **pp)
    CERASTES_REQUIRES(cerastes_string(*pp))  // <- here
{
  (void)pp;
  return 0;
}
