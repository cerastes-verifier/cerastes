// expect: error check @ L26
// mode: c23, c++20
// twin: tests/memory/str_empty_string.c
// Pins: 0075 item 3: an array holding only a zero is claimed to have length 1
// Pre-registered from record 0075 item 3 (Part B), before any run: check at the marked line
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

size_t empty(void)
{
  char e[1] = {0};
  size_t n = my_strlen(e);
  CERASTES_CHECK(n == 1);  // <- here
  return n;
}
