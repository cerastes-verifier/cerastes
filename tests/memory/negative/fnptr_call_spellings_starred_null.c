// expect: error null-dereference @ L11
// mode: c23, c++20
// twin: tests/memory/fnptr_call_spellings.c
// Pins: record 0076 item 6: `(*f)(x)` has the same `fp != NULL` row as `f(x)`
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int starred(int (*f)(int), int x)
{
  return (*f)(x);  // <- here
}
