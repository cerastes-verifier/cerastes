// expect: rejected cerastes-function_pointer_recursion @ L28
// mode: c23, c++20
// twin: tests/memory/fnptr_pass_through.c
// Pins: record 0076 item 7: no run recurses (the wrapper passes another function on), and it is refused all the same: an implementer calls through the type
// Pre-registered from record 0076 (draft of 2026-12-21), before any run; UNSURE: one diagnostic per cycle, and no `cerastes-missing_decreases` beside it for the unmeasured functions of the cycle
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int apply(int (*f)(int), int x)
    CERASTES_REQUIRES(f != NULL)
{
  return f(x);
}

int wrap(int x)
{
  return apply(inc, x);
}

int use(int x)
{
  return apply(wrap, x);  // <- here
}
