// expect: error check @ L20
// mode: c23, c++20
// twin: doc/modules/ROOT/examples/memory/const_objects.c
// The value of a const object is the one it was defined with: a claim of another value fails.
// tag::source[]
#include <cerastes.h>

int load(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{ return *p; }

int use(void)
{
  const int limit = 3;
  const int a[3] = {1, 2, 3};
  int m = load(&limit);
  int b = load(&a[1]);
  // a[1] is 2
  CERASTES_CHECK(m == 3 && b == 3);
  return m + b;
}
// end::source[]
