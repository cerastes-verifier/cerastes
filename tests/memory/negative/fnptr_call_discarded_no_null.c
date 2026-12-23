// expect: error null-dereference @ L11
// mode: c23, c++20
// twin: tests/memory/fnptr_call_nested.c
// Pins: record 0076 item 6: a call through a pointer whose result is discarded has the `fp != NULL` row
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int discarded(int (*f)(int), int x)
{
  f(x);  // <- here
  return x;
}
