// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 5, 7: an implementer that is directly recursive with a measure
// Pre-registered from record 0076 (draft of 2026-12-21), before any run
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

unsigned down(unsigned n)
    CERASTES_DECREASES(n)
{
  if (n == 0U) {
    return 0U;
  }
  return down(n - 1U);
}

unsigned use(unsigned n)
{
  unsigned (*p)(unsigned) = down;
  return p(n);
}
