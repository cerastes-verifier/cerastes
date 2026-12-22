// expect: rejected cerastes-unsequenced_modification @ L22
// mode: c23, c++20
// twin: tests/memory/fnptr_two_calls.c
// Pins: record 0076 item 6: the callee of a call is read unsequenced with a write in the other operand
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
  int (*p)(int) = inc;
  return p(1) < ((p = dec), 2);  // <- here
}
