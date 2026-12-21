// expect: rejected cerastes-function_pointer_recursion @ L16
// mode: c23, c++20
// twin: tests/memory/fnptr_impl_measured_recursion.c
// Pins: record 0076 item 7: a measure does not cover a recursion through a pointer (the dispatcher has none)
// Pre-registered from record 0076 (draft of 2026-12-21), before any run; UNSURE: one diagnostic per cycle, and no `cerastes-missing_decreases` beside it for the unmeasured functions of the cycle
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

unsigned self(unsigned n)
    CERASTES_DECREASES(n)
{
  if (n == 0U) {
    return 0U;
  }
  unsigned (*p)(unsigned) = self;  // <- here
  return p(n - 1U);
}
