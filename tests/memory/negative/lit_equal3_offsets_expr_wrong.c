// expect: error postcondition @ L24
// mode: c23, c++20
// twin: tests/memory/lit_equal3_offsets_expr.c
// Pins: the same expression with the result claimed to be 3 (it is 4)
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
    CERASTES_ENSURES(r, r == 3)
{
  return my_strlen("ab\0cd") + my_strlen("ab\0cd" + 2) + my_strlen("ab\0cd" + 3) + my_strlen(&"ab\0cd"[5]);  // <- here
}
