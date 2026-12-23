// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 5, 7: an implementer whose `requires` is over a `const` global: the dispatcher knows the value
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

static const int limit = 5;

int bounded(int x)
    CERASTES_REQUIRES(limit > 0)
{
  if (x < limit) {
    return x;
  }
  return limit;
}

int use(int x)
{
  int (*p)(int) = bounded;
  return p(x);
}
