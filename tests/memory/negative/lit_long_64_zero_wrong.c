// expect: error postcondition @ L24
// mode: c23, c++20
// twin: tests/long/memory/lit_long_64.c
// Pins: a 64-byte literal with a zero at byte 40: as a string it is 40 long, and 64 is claimed (the string stops at the embedded zero)
// Pre-registered from record 0075 items 8 and 10 (S61 (b) s61_b_scale64_zero_fail) (Part C1), before any run: postcondition at the marked line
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

size_t whole(void)
    CERASTES_ENSURES(r, r == 64)
{
  return my_strlen("abcdefghijklmnopqrstuvwxyzabcdefghijklmn\0pqrstuvwxyzabcdefghijkl");  // <- here
}
