// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: the empty literal: one byte (the terminator), length 0, read at index 0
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

size_t length(void)
    CERASTES_ENSURES(r, r == 0)
{
  return my_strlen("");
}

int terminator(void)
    CERASTES_ENSURES(r, r == 0)
{
  return ""[0];
}
