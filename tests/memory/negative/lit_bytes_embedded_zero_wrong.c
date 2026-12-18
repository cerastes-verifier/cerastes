// expect: error postcondition @ L24
// mode: c23, c++20
// twin: tests/memory/lit_bytes_embedded_zero.c
// Pins: the length of "ab\0cd" as a string is claimed to be 5 (the number of bytes before the terminator): the string stops at the embedded zero
// Pre-registered from record 0075 items 8 and 10 (Part C1), before any run: postcondition at the marked line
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
    CERASTES_ENSURES(r, r == 5)
{
  return my_strlen("ab\0cd");  // <- here
}
