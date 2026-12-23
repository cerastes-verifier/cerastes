// expect: error null-dereference @ L13
// mode: c23, c++20
// twin: tests/memory/fnptr_null_guards.c
// Pins: record 0076 item 2, 6: `if (!f)` calls on the null path
// Pre-registered from record 0076 (draft of 2026-12-21), before any run
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int by_not(int (*f)(int), int x)
{
  if (!f) {
    return f(x);  // <- here
  }
  return 0;
}
