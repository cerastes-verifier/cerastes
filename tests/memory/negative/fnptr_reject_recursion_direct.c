// expect: rejected cerastes-function_pointer_recursion @ L11
// mode: c23, c++20
// twin: tests/memory/fnptr_no_cycle.c
// Pins: record 0076 item 7: a function converts itself and calls through the pointer
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int self(int x)
{
  int (*p)(int) = self;  // <- here
  if (x > 0) {
    return p(x - 1);
  }
  return 0;
}
