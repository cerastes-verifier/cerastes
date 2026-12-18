// expect: error check @ L26
// mode: c23, c++20
// twin: tests/memory/const_array_chain.c
// Pins: g checks that the string's length is 12 (it is 13)
// Pre-registered from record 0075 items 9 and 11 (b) (Part C2), before any run: check at the marked line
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
{
  size_t n = my_strlen(K);
  CERASTES_CHECK(n == 12);  // <- here
  (void)n;
  return K[1];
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
