// expect: error permission @ L12
// mode: c23, c++20
// twin: tests/memory/const_conv_literal_cast.c
// Pins: a write through `(char *)"abc"`
// Pre-registered from record 0078 items 2, 3 and 13 (Part C), before any run
#include <cerastes.h>
#include <stddef.h>

void f(void)
{
  char *p = (char *)"abc";
  p[0] = 'x';  // <- here
}
