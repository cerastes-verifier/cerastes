// expect: error null-dereference @ L12
// mode: c23, c++20
// twin: tests/memory/fnptr_null_guards.c
// Pins: record 0076 item 2, 6: the arms of `?:` swapped
// Pre-registered from record 0076 (draft of 2026-12-21), before any run
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int by_arm(int (*f)(int), int x)
{
  return f ? 0 : f(x);  // <- here
}
