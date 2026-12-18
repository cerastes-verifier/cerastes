// expect: error check @ L24
// mode: c23, c++20
// twin: tests/memory/lit_chain_three.c
// Pins: g checks that the literal's length is 12 (s61_b_chain_wronglen_fail)
// Pre-registered from record 0075 items 8, 9 and 10 (Part C1), before any run: check at the marked line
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
{
  size_t n = my_strlen("Hello, world!");
  CERASTES_CHECK(n == 12);  // <- here
  (void)n;
  return "Hello, world!"[1];
}

int f(void)
{
  return g();
}

int main(void)
{
  int c = f();
  (void)c;
  return 0;
}
