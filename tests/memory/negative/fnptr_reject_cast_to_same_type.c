// expect: rejected cerastes-unsupported_expression @ L16
// mode: c23, c++20
// twin: tests/memory/fnptr_conv_sites.c
// Pins: record 0076 item Not built: a written cast, even to the type itself: a designator under a cast is at no conversion site
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int use(void)
{
  int (*p)(int) = (int (*)(int))inc;  // <- here
  return p(0);
}
