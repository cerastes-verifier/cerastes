// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 6 (iii): a static local array as the argument, in main (a static local's value is known there only): strlen 3, then after buf[1] = 0 strlen 1
// Pre-registered from record 0075 item 6 (iii) (Part B), before any run: verifies in both modes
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

int main(void)
{
  static char buf[4] = "abc";
  size_t n = my_strlen(buf);
  CERASTES_CHECK(n == 3);
  buf[1] = 0;
  size_t m = my_strlen(buf);
  CERASTES_CHECK(m == 1);
  (void)n;
  (void)m;
  return 0;
}
