// expect: error check @ L23
// mode: c23, c++20
// twin: doc/modules/ROOT/examples/memory/const_static.c
// The value of a const object with static storage is the one it was defined with, also through a pointer: a claim of another value fails.
// tag::source[]
#include <cerastes.h>

static const int limit = 100;

int clamp(int x, const int *bound)
    CERASTES_REQUIRES(cerastes_reads(*bound))
    CERASTES_ENSURES(r, cerastes_reads(*bound) && (x < *bound ? r == x : r == *bound))
{
  if (x < *bound) { return x; }
  return *bound;
}

int main(void)
{
  int high = clamp(250, &limit);
  const int *seen = &limit;
  // the clamp stops at limit, which is 100
  CERASTES_CHECK(high == 250 && *seen == 100);
  return high - *seen;
}
// end::source[]
