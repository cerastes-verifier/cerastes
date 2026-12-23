// expect: rejected cerastes-function_pointer_recursion @ L13
// mode: c23, c++20
// twin: tests/memory/fnptr_no_cycle.c
// Pins: record 0076 item 7: a cycle of two edges through pointers of two types is one diagnostic, at the first conversion site in source order
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

long back(long x);

int forth(int x)
{
  long (*q)(long) = back;  // <- here
  return x > 0 && q(x) != 0;
}

long back(long x)
{
  int (*p)(int) = forth;
  return x > 0 ? p(1) : 0;
}
