// expect: error precondition @ L18
// mode: c23, c++20
// twin: tests/memory/fnptr_call.c
// Pins: record 0076 item 3, 6: a null constant passed where the callee requires `f != NULL`: an ordinary `precondition` at that call
// Pre-registered from record 0076 (draft of 2026-12-21), before any run
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int apply(int (*f)(int), int x)
    CERASTES_REQUIRES(f != NULL)
{
  return f(x);
}

int use(int x)
{
  return apply(NULL, x);  // <- here
}
