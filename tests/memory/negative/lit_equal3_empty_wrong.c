// expect: error postcondition @ L26
// mode: c23, c++20
// twin: tests/memory/lit_equal3_empty.c
// Pins: the same function with the result claimed to be 1 (it is 0)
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
    CERASTES_ENSURES(r, r == 1)
{
  const char *a = "";
  const char *b = "";
  return my_strlen("") + (size_t)a[0] + (size_t)b[0];  // <- here
}
