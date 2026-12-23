// expect: error null-dereference @ L17
// mode: c23, c++20
// twin: tests/memory/fnptr_conditional_null.c
// Pins: record 0076 item 2, 6: the null arm of `?:` reaches the call's row
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int pick(int c, int x)
{
  int (*p)(int) = c != 0 ? inc : NULL;
  return p(x);  // <- here
}
