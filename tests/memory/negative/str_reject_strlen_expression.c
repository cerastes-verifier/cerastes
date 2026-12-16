// expect: rejected cerastes-string @ L10
// mode: c23, c++20
// twin: tests/memory/str_term_positions.c
// Pins: 0075 item 4 (refused, tag string): the operand of cerastes_strlen is a parameter, not an expression: s + 1
// Pre-registered from record 0075 item 4 (Part B), before any run: rejected cerastes-string at the marked line
#include <cerastes.h>
#include <stddef.h>

size_t f(const char *s)
    CERASTES_REQUIRES(cerastes_string(s) && 1 <= cerastes_strlen(s + 1))  // <- here
{
  (void)s;
  return 0;
}
