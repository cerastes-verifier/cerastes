// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a literal handed down through two string parameters: main passes "hello" to outer, which passes its own parameter to inner (item 6 (ii): the caller's ghost formal); neither names the literal, only main does
// Pre-registered from record 0075 items 6 (i) and (ii), 8 and 9 (Part C1), before any run: verifies in both modes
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

size_t inner(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s) && r == cerastes_strlen(s))
{
  return my_strlen(s);
}

size_t outer(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s) && r == cerastes_strlen(s))
{
  return inner(s);
}

int main(void)
{
  size_t n = outer("hello");
  CERASTES_CHECK(n == 5);
  size_t m = outer(&"hello"[2]);
  CERASTES_CHECK(m == 3);
  (void)n;
  (void)m;
  return 0;
}
