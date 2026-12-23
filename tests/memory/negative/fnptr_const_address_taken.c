// expect: rejected cerastes-unsupported_type @ L16
// mode: c23, c++20
// twin: tests/memory/fnptr_const.c
// Pins: record 0076 item 2, Not built (S15): a `const` function pointer whose address is taken (declaration and `&p` on one line)
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int use(void)
{
  int (*const p)(int) = inc; (void)&p;  // <- here
  return p(1);
}
