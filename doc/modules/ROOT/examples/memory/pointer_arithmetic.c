// expect: verified
// expect: native-ok
// mode: c23, c++20
// tag::source[]
#include <cerastes.h>

int last(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 < n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == p[n - 1])
{
  return *(p + n - 1);
}

int from_end(void)
    CERASTES_ENSURES(r, r == 3)
{
  int a[4] = {1, 2, 3, 4};
  int *end = a + 4;
  return *(end - 2);
}
// end::source[]
