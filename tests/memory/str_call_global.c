// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 6 (iii): a global array as the argument (the value is known in main only, record 0041 item 12): strlen 3, then after g[1] = 0 strlen 1
// Pre-registered from record 0075 item 6 (iii) (Part B), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>
static char g[4] = "abc";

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

int main(void)
{
  size_t n = my_strlen(g);
  CERASTES_CHECK(n == 3);
  g[1] = 0;
  size_t m = my_strlen(g);
  CERASTES_CHECK(m == 1);
  (void)n;
  (void)m;
  return 0;
}
