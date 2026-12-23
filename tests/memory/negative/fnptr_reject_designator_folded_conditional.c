// expect: rejected cerastes-unsupported_expression @ L21
// mode: c23, c++20
// twin: tests/memory/fnptr_conv_sites.c
// Pins: record 0076 item 4: `1 ? inc : dec` folds to the constant of a designator and is told apart by its source tree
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
  int (*p)(int) = 1 ? inc : dec;  // <- here
  return p(0);
}
