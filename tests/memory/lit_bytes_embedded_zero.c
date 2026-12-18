// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: an embedded zero ("ab\0cd", 5 bytes and a terminator): subscripts see every byte, a string argument measures to the first zero (2), and the part after the zero is a string of its own (from index 3 it measures 2)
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

int bytes(void)
    CERASTES_ENSURES(r, r == 97 + 98 + 0 + 99 + 100 + 0)
{
  return "ab\0cd"[0] + "ab\0cd"[1] + "ab\0cd"[2] + "ab\0cd"[3] + "ab\0cd"[4] + "ab\0cd"[5];
}

size_t first_part(void)
    CERASTES_ENSURES(r, r == 2)
{
  return my_strlen("ab\0cd");
}

size_t second_part(void)
    CERASTES_ENSURES(r, r == 2)
{
  return my_strlen(&"ab\0cd"[3]);
}
