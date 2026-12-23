// expect: error precondition @ L18
// mode: c23, c++20
// twin: tests/memory/fnptr_designator_forms.c
// Pins: record 0076 item 4: the integer constant 0 is the null pointer at an argument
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
  return apply(0, x);  // <- here
}
