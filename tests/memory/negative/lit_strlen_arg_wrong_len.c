// expect: error check @ L24
// mode: c23, c++20
// twin: tests/memory/lit_strlen_arg.c
// Pins: the length of "Hello, world!" is claimed to be 14 (the terminator counted): the check fails
// Pre-registered from record 0075 items 6 (i), 8 and 10 (Part C1), before any run: check at the marked line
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

int main(void)
{
  size_t n = my_strlen("Hello, world!");
  CERASTES_CHECK(n == 14);  // <- here
  (void)n;
  return 0;
}
