// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a read-only const char array three calls deep: main calls f, f calls g, only g names it (a string argument; the folded read of K[1] in C is the initializer's cell, a memory read in C++); f and main hold its group through the call edges
// Pre-registered from record 0075 items 9 and 11 (b) (the shape of S61 (b)'s s61_b_chain, over a const array) (Part C2), before any run: verifies in both modes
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
  return 0;
}
