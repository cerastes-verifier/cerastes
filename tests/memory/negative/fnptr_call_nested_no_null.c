// expect: error null-dereference @ L11
// mode: c23, c++20
// twin: tests/memory/fnptr_call_nested.c
// Pins: record 0076 item 6: the calls of `f(f(x))` have the `fp != NULL` row
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int twice(int (*f)(int), int x)
{
  return f(f(x));  // <- here
}
