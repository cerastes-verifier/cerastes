// expect: rejected cerastes-string @ L14
// mode: c23, c++20
// twin: tests/memory/str_strlen_index.c
// Pins: 0075 item 3 (M8; question Q2 of report 1, answered by the orchestrator): the string atom is written in a requires and, giving back, in an ensures; inside the body a loop invariant states cerastes_reads_range(s, cerastes_strlen(s) + 1) instead, so the atom itself in a loop invariant is refused
// Pre-registered from record 0075 item 3 (Part B), before any run: rejected cerastes-string at the marked line
#include <cerastes.h>
#include <stddef.h>

size_t f(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s))
{
  size_t i = 0;
  CERASTES_INVARIANT(cerastes_string(s) && i <= cerastes_strlen(s))  // <- here
  CERASTES_DECREASES(cerastes_strlen(s) - i)
  while (s[i] != 0) {
    i++;
  }
  return i;
}
