// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 items 4 and 6 (ii): recursion on s + 1: the call needs the row 1 <= strlen(s), which s[0] != 0 gives (no zero below the length); cerastes_strlen as the function's measure
// Pre-registered from record 0075 item 4 and 6 (ii) (Part B), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>

size_t rec(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(r, cerastes_string(s) && r == cerastes_strlen(s))
    CERASTES_DECREASES(cerastes_strlen(s))
{
  if (s[0] == 0) {
    return 0;
  }
  return 1 + rec(s + 1);
}
