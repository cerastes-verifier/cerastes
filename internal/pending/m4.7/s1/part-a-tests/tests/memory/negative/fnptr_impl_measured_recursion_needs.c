// expect: error function-type @ L22
// mode: c23, c++20
// twin: tests/memory/fnptr_impl_measured_recursion.c
// Pins: record 0076 item 5, 7: the recursive implementer also needs a bound on its argument, which its own calls satisfy and the type does not give
// Pre-registered from record 0076 (draft of 2026-12-21), before any run
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

unsigned down(unsigned n)
    CERASTES_REQUIRES(n < 10U)
    CERASTES_DECREASES(n)
{
  if (n == 0U) {
    return 0U;
  }
  return down(n - 1U);
}

unsigned use(void)
{
  unsigned (*p)(unsigned) = down;  // <- here
  return p(3U);
}
