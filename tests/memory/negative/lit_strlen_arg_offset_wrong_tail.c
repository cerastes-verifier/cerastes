// expect: error check @ L24
// mode: c23, c++20
// twin: tests/memory/lit_strlen_arg_offset.c
// Pins: the length of "abc" + 3 is claimed to be 1: the check fails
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
  size_t n = my_strlen("abc" + 3);
  CERASTES_CHECK(n == 1);  // <- here
  (void)n;
  return 0;
}
