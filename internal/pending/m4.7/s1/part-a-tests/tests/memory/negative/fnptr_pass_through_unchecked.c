// expect: error precondition @ L18
// mode: c23, c++20
// twin: tests/memory/fnptr_pass_through.c
// Pins: record 0076 item 3, 6: passed on without the callee's `f != NULL`: the `precondition` is at the inner call
// Pre-registered from record 0076 (draft of 2026-12-21), before any run
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int apply(int (*f)(int), int x)
    CERASTES_REQUIRES(f != NULL)
{
  return f(x);
}

int apply2(int (*f)(int), int x)
{
  return apply(f, x);  // <- here
}
