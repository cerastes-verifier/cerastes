// expect: error postcondition @ L28
// mode: c23, c++20
// twin: tests/memory/const_array_chain.c
// Pins: g's postcondition claims the byte read is 102 ('f') where K[1] is 101 ('e'): the claim fails at g's return, so f and main see the weaker (true) postcondition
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

static const char K[] = "Hello, world!";

int g(void)
    CERASTES_ENSURES(r, r == 102)
{
  size_t n = my_strlen(K);
  (void)n;
  return K[1];  // <- here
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
