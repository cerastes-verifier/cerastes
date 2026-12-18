// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a literal three calls deep (S61 (b) s61_b_chain): main calls f, f calls g, only g names the literal; f and main hold its implicit read atom through the call edges. g reads byte 1 and measures the literal
// Pre-registered from record 0075 items 8, 9 and 10 (Part C1), before any run: verifies in both modes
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
    CERASTES_ENSURES(r, r == 101)
{
  size_t n = my_strlen("Hello, world!");
  CERASTES_CHECK(n == 13);
  (void)n;
  return "Hello, world!"[1];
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
