// expect: frontend-error expr_not_a_modifiable_lvalue @ L22
// mode: c23, c++20
// twin: tests/memory/fnptr_const.c
// Pins: record 0076 item 2: the front end enforces the qualifier of a `const` function pointer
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

int use(int x)
{
  int (*const p)(int) = inc;
  p = dec;  // <- here
  return p(x);
}
