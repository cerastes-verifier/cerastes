// expect: error function-type:precondition @ L22
// mode: c23, c++20
// twin: tests/memory/fnptr_impl_requires_global.c
// Pins: record 0076 item 5: an implementer whose `requires` over a `const` global does not hold
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

static const int limit = 5;

int bounded(int x)
    CERASTES_REQUIRES(limit > 10)
{
  if (x < limit) {
    return x;
  }
  return limit;
}

int use(int x)
{
  int (*p)(int) = bounded;  // <- here
  return p(x);
}
