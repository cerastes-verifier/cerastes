// expect: rejected cerastes-unsupported_expression @ L22
// mode: c23
// c-only: `_Generic` is C's
// twin: tests/memory/fnptr_conv_sites.c
// Pins: record 0076 item 4: `_Generic` folds to the constant of a designator and is told apart by its source tree
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int dec(int x)
{
  return x > INT_MIN ? x - 1 : x;
}

int use(void)
{
  int (*p)(int) = _Generic(0, int: inc, default: dec);  // <- here
  return p(0);
}
