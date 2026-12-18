// expect: error check @ L43
// mode: c23, c++20
// twin: tests/memory/const_array_chain.c
// Pins: vacuity of the chain's rows: CERASTES_CHECK(false) at the end of main fails with the groups of K held by every function in the chain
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
    CERASTES_ENSURES(r, r == 101)
{
  size_t n = my_strlen(K);
  CERASTES_CHECK(n == 13);
  (void)n;
  return K[1];
}

int f(void)
    CERASTES_ENSURES(r, r == 101)
{
  return g();
}

int main(void)
{
  int c = f();
  CERASTES_CHECK(c == 101);
  (void)c;
  CERASTES_CHECK(false);  // <- here
  return 0;
}
