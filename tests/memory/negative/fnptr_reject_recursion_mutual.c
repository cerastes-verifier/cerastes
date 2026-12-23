// expect: rejected cerastes-function_pointer_recursion @ L21
// mode: c23, c++20
// twin: tests/memory/fnptr_no_cycle.c
// Pins: record 0076 item 7: one edge through a pointer, one direct
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int even(int x);

int odd(int x)
{
  if (x > 0) {
    return even(x - 1);
  }
  return 0;
}

int even(int x)
{
  int (*p)(int) = odd;  // <- here
  if (x > 0) {
    return p(x - 1);
  }
  return 1;
}
