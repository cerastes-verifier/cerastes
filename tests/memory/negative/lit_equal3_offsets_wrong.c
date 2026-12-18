// expect: error postcondition @ L28
// mode: c23, c++20
// twin: tests/memory/lit_equal3_offsets.c
// Pins: the same function with the sum claimed to be 5 (it is 4)
// Pre-registered from record 0075 item 10 (i) (Part C1), before any run: postcondition at the marked line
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

size_t f(void)
    CERASTES_ENSURES(r, r == 5)
{
  size_t a = my_strlen("ab\0cd");
  size_t b = my_strlen("ab\0cd" + 2);
  size_t c = my_strlen("ab\0cd" + 3);
  size_t d = my_strlen(&"ab\0cd"[5]);
  return a + b + c + d;  // <- here
}
