// expect: rejected cerastes-pure_function @ L10
// mode: c23, c++20
// twin: tests/memory/fnptr_pass_through.c
// Pins: record 0076 item Not built: a `pure` function with a function pointer parameter
// Pre-registered from record 0076 (draft of 2026-12-21), before any run; UNSURE: that one diagnostic is printed: the application in the `requires` may be reported too
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

CERASTES_PURE bool is_set(int (*f)(int))  // <- here
{
  return f != NULL;
}

int use(int (*g)(int))
    CERASTES_REQUIRES(is_set(g))
{
  return g != NULL;
}
