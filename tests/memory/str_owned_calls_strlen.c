// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 items 3 and 6 (ii): an owned function lends its range to a read-string callee (the share of the owned atom), then writes the terminator with itself (s[n] = 0) and a non-zero first character; the owned atom is given back with both rows
// Pre-registered from record 0075 item 3 and 6 (ii) (Part B), before any run: verifies in both modes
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

void rewrite(char *s)
    CERASTES_REQUIRES(cerastes_owns_string(s))
    CERASTES_ENSURES(cerastes_owns_string(s))
{
  size_t n = my_strlen(s);
  s[n] = 0;
  if (0 < n) {
    s[0] = 'y';
  }
}
