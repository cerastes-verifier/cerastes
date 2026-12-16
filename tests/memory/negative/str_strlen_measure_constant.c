// expect: error termination @ L15
// mode: c23, c++20
// twin: tests/memory/str_strlen_index.c
// Pins: 0075 item 4 (a measure): the measure strlen(s) does not decrease with i
// Pre-registered from record 0075 item 4 (Part B), before any run: termination at the marked line
#include <cerastes.h>
#include <stddef.h>

size_t my_strlen(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s) && r == cerastes_strlen(s))
{
  size_t i = 0;
  CERASTES_INVARIANT(i <= cerastes_strlen(s))
  CERASTES_DECREASES(cerastes_strlen(s))  // <- here
  while (s[i] != 0) {
    i++;
  }
  return i;
}
