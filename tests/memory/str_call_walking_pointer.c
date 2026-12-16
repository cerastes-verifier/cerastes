// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 6 (iv) and 0065 item 13: a pointer local that a loop steps (q == s + i with a counter, the equality form 0065 item 6 builds) is tied to its root: after the loop my_strlen(q) is the root's rule at q's offset, which is the terminator, so 0
// Pre-registered from record 0075 item 6 (iv) (Part B), before any run: verifies in both modes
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

size_t at_end(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s) && r == 0)
{
  const char *q = s;
  size_t i = 0;
  CERASTES_INVARIANT(i <= cerastes_strlen(s) && q == s + i)
  CERASTES_DECREASES(cerastes_strlen(s) - i)
  while (*q != 0) {
    q++;
    i++;
  }
  (void)i;
  return my_strlen(q);
}
