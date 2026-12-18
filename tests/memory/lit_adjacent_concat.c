// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: adjacent literals are one literal after translation phase 6: "ab" "cd" is the bytes of "abcd" (EDG's ck_string holds the concatenation)
// Pre-registered from record 0075 items 8 and 10 (Part C1), before any run: verifies in both modes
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

size_t joined(void)
    CERASTES_ENSURES(r, r == 4)
{
  return my_strlen("ab" "cd");
}

int third(void)
    CERASTES_ENSURES(r, r == 99)
{
  return ("ab" "cd")[2];
}
