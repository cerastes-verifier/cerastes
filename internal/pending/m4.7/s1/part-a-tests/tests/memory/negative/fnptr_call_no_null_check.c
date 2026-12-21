// expect: error null-dereference @ L17
// mode: c23, c++20
// twin: tests/memory/fnptr_call.c
// Pins: record 0076 item 6: the `fp != NULL` row of a call through a pointer, at the call
// Pre-registered from record 0076 (draft of 2026-12-21), before any run
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int apply(int (*f)(int), int x)
{
  return f(x);  // <- here
}
