// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 items 3 to 5: strlen in index form over a read string atom: the ghost length in the loop invariant (i <= strlen(s)) and the measure (strlen(s) - i), the result equal to it, the atom given back (S61 (a) strlen)
// Pre-registered from record 0075 item 3, 4 and 5 (Part B), before any run: verifies in both modes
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
