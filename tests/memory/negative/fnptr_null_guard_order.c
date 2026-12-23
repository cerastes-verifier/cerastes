// expect: error null-dereference @ L11
// mode: c23, c++20
// twin: tests/memory/fnptr_null_guards.c
// Pins: record 0076 item 2, 6: the test after the call: `f(x) > 0 && f != NULL`
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int by_and(int (*f)(int), int x)
{
  return f(x) > 0 && f != NULL;  // <- here
}
