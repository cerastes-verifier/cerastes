// expect: rejected cerastes-function_pointer_recursion @ L21
// mode: c23, c++20
// twin: tests/memory/fnptr_pass_through.c
// Pins: record 0076 item 7: a function passes itself to a function that calls its argument
// Pre-registered from record 0076 (draft of 2026-12-21), before any run; UNSURE: one diagnostic per cycle, and no `cerastes-missing_decreases` beside it for the unmeasured functions of the cycle
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int apply(int (*f)(int), int x)
    CERASTES_REQUIRES(f != NULL)
{
  return f(x);
}

int down(int x)
{
  if (x <= 0) {
    return 0;
  }
  return apply(down, x - 1);  // <- here
}
