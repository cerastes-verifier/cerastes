// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a string literal as the argument of a string parameter (the interim pin str_reject_arg_literal.c, retired with C1, owner answer 635): the constant length from the bytes (13 for "Hello, world!"), checked exactly, the same literal written twice in one expression (two occurrences: two blocks, one per occurrence, record 0075 item 10 (a); each is held at write / (L + 1) and the lend of each is capped by its own group share, item 10 (i)), the empty literal, a caller in main
// Pre-registered from record 0075 items 6 (i), 8 and 10 (Part C1), before any run: verifies in both modes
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

size_t hello(void)
    CERASTES_ENSURES(r, r == 13)
{
  return my_strlen("Hello, world!");
}

size_t twice(void)
    CERASTES_ENSURES(r, r == 26)
{
  return my_strlen("Hello, world!") + my_strlen("Hello, world!");
}

size_t nothing(void)
    CERASTES_ENSURES(r, r == 0)
{
  return my_strlen("");
}

int main(void)
{
  size_t n = hello();
  CERASTES_CHECK(n == 13);
  (void)n;
  return 0;
}
