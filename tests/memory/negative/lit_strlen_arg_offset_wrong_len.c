// expect: error postcondition @ L24
// mode: c23, c++20
// twin: tests/memory/lit_strlen_arg_offset.c
// Pins: the length of "abc" + 1 is claimed to be 3 (the length of the whole literal): the postcondition fails
// Pre-registered from record 0075 items 6 (i), 8 and 10 (Part C1), before any run: postcondition at the marked line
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

size_t tail1(void)
    CERASTES_ENSURES(r, r == 3)
{
  return my_strlen("abc" + 1);  // <- here
}
