// expect: error null-dereference @ L13
// mode: c23, c++20
// twin: tests/memory/fnptr_null_guards.c
// Pins: record 0076 item 2, 6: the call in the branch where the pointer IS null
// Pre-registered from record 0076 (draft of 2026-12-21), before any run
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
