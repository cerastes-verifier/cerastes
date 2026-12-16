// expect: rejected cerastes-string @ L10
// mode: c23, c++20
// twin: tests/memory/str_strlen_index.c
// Pins: 0075 item 3 (refused, tag string): cerastes_string on a pointer to a type that is not a character type
// Pre-registered from record 0075 item 3 (Part B), before any run: rejected cerastes-string at the marked line
#include <cerastes.h>
#include <stddef.h>

size_t f(const int *p)
    CERASTES_REQUIRES(cerastes_string(p))  // <- here
{
  (void)p;
  return 0;
}
