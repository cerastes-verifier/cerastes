// expect: error postcondition @ L24
// mode: c23, c++20
// twin: tests/memory/lit_no_main.c
// Pins: the same unit without main with a wrong length
// Pre-registered from record 0075 items 8 and 9 (Part C1), before any run: postcondition at the marked line
#include <cerastes.h>
#include <stddef.h>
size_t my_strlen(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s) && r == cerastes_strlen(s))
{
  size_t i = 0;
  CERASTES_INVARIANT(i <= cerastes_strlen(s))
  CERASTES_DECREASES(cerastes_strlen(s) - i)
  while (s[i] != 0) {
    i++;
  }
  return i;
}

size_t greeting_length(void)
    CERASTES_ENSURES(r, r == 6)
{
  return my_strlen("hello");  // <- here
}
