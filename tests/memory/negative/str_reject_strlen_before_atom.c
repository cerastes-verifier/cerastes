// expect: rejected cerastes-string @ L10
// mode: c23, c++20
// twin: tests/memory/str_term_positions.c
// Pins: 0075 item 4 (refused, tag string): the term stands after the atom in a requires: here it stands before
// Pre-registered from record 0075 item 4 (Part B), before any run: rejected cerastes-string at the marked line
#include <cerastes.h>
#include <stddef.h>

size_t f(const char *s, size_t n)
    CERASTES_REQUIRES(n <= cerastes_strlen(s) && cerastes_string(s))  // <- here
{
  (void)s;
  return n;
}
