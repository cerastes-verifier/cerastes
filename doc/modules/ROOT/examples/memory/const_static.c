// expect: verified
// expect: native-ok
// mode: c23, c++20
// A const variable with static storage whose address is taken is read-only storage: it is lent to a function and read through a pointer.
// Derived from tests/memory/const_stat_scalar_reads_param.c and const_stat_scalar_static_local.c.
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

int step(void)
    CERASTES_ENSURES(r, r == 10)
{
  static const int width = 10;
  const int *p = &width;         // a static const local has an address too
  return *p;
}

int main(void)
{
  int low = clamp(7, &limit);
  int high = clamp(250, &limit);
  int s = step();
  const int *seen = &limit;      // the value is known through a pointer
  CERASTES_CHECK(low == 7 && high == 100 && s == 10 && *seen == 100);
  (void)(low + s);
  return high - *seen;
}
// end::source[]
