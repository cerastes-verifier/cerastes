// expect: error null-dereference @ L12
// mode: c23, c++20
// twin: tests/memory/fnptr_null_guards.c
// Pins: record 0076 item 2, 6: the call in the branch where the pointer IS null
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int by_compare(int (*f)(int), int x)
{
  if (f == NULL) {
    return f(x);  // <- here
  }
  return 0;
}
