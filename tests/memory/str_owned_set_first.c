// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 items 3 and 4 (question 583): the owned atom's exits: a function stores a non-zero character at s[0] under 0 < strlen(s) and returns the old length, which the ensures keeps as the entry value (r == cerastes_strlen(s)); the restated rows hold (no zero is stored, the terminator is untouched)
// Pre-registered from record 0075 item 3 and 4 (Part B), before any run: verifies in both modes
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

size_t set_first(char *s)
    CERASTES_REQUIRES(cerastes_owns_string(s))
    CERASTES_ENSURES(r, cerastes_owns_string(s) && r == cerastes_strlen(s))
{
  size_t n = my_strlen(s);
  if (0 < n) {
    s[0] = 'x';
  }
  return n;
}
