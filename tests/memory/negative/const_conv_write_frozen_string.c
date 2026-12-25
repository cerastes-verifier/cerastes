// expect: error permission @ L12
// mode: c23, c++20
// twin: tests/memory/const_conv_owns.c
// Pins: a write through `(char *)` into the terminator of a frozen character array: the character arrays have their own freeze method
// Pre-registered from record 0078 items 2, 3 and 13 (Part C), before any run
#include <cerastes.h>
#include <stddef.h>

int f(void)
{
  const char s[] = "abc";
  ((char *)s)[3] = 'x';  // <- here
  return s[0];
}
