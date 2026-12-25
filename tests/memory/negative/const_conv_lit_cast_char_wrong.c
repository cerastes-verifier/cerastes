// expect: error permission @ L11
// mode: c23, c++20
// twin: tests/memory/const_conv_lit_cast_char.c
// Pins: a write through `(char *)` of `(const char *)"abc"`
#include <cerastes.h>
#include <stddef.h>
int first(void)
{
  const char *p = (const char *)"abc";
  char *q = (char *)p;
  q[0] = 'x';  // <- here
  return p[0];
}
