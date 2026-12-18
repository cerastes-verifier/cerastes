// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: two literals of equal bytes: the contents are known and equal through either pointer; nothing is claimed about their addresses
// Pre-registered from record 0075 item 8 (Part C1), before any run: verifies in both modes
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

int same_bytes(void)
    CERASTES_ENSURES(r, r == 1)
{
  const char *p = "abc";
  const char *q = "abc";
  CERASTES_CHECK(p[1] == q[1]);
  return p[0] == q[0] && my_strlen(p) == my_strlen(q);
}
