// expect: error postcondition @ L27
// mode: c23, c++20
// twin: tests/memory/lit_long_16.c
// Pins: the last byte of the 16-byte literal is claimed to be 113 where it is 112
// Pre-registered from record 0075 items 8 and 18 (Part C1), before any run: postcondition at the marked line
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

int g(void)
    CERASTES_ENSURES(r, r == 113)
{
  size_t n = my_strlen("abcdefghijklmnop");
  CERASTES_CHECK(n == 16);
  (void)n;
  return "abcdefghijklmnop"[15];  // <- here
}

int f(void)
    CERASTES_ENSURES(r, r == 113)
{
  return g();
}

int main(void)
{
  int c = f();
  CERASTES_CHECK(c == 113);
  (void)c;
  return 0;
}
