// expect: rejected cerastes-function_pointer_recursion @ L15
// mode: c23, c++20
// twin: tests/memory/fnptr_impl_measured_recursion.c
// Pins: record 0076 item 7: a measure does not cover a recursion through a pointer (the dispatcher has none)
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
