// expect: error postcondition @ L28
// mode: c23, c++20
// twin: tests/memory/const_array_beside_literal.c
// Pins: the sum claimed to be 6 (it is 5): the postcondition fails at the return
// Pre-registered from record 0075 items 9 and 11 (b) (Part C2), before any run: postcondition at the marked line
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

static const char K[] = "abc";

size_t both(void)
    CERASTES_ENSURES(r, r == 6)
{
  size_t a = my_strlen(K);
  size_t b = my_strlen("xy");
  return a + b;  // <- here
}

int main(void)
{
  size_t n = both();
  (void)n;
  return 0;
}
