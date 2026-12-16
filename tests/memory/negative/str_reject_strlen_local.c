// expect: rejected cerastes-string @ L15
// mode: c23, c++20
// twin: tests/memory/str_term_positions.c
// Pins: 0075 item 4 (refused, tag string): cerastes_strlen of a pointer local, not of a parameter whose atom the requires holds
// Pre-registered from record 0075 item 4 (Part B), before any run: rejected cerastes-string at the marked line
// Pre-run correction (first run, question 160): in c++20 the unused local q drew warning 550-D (set but never used) at L13; q is used now so the pin names one cause in both modes
#include <cerastes.h>
#include <stddef.h>

size_t f(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s))
{
  const char *q = s;
  CERASTES_CHECK(cerastes_strlen(q) <= cerastes_strlen(s));  // <- here
  return q != 0 ? 0 : 1;
}
