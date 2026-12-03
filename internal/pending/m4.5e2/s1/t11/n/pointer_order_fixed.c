// expect: verified
// expect: native-ok
// mode: c23, c++20
// The same ordering, fixed: both pointers are places of one range the contract owns.
// tag::source[]
#include <cerastes.h>

bool before(int *p, int n, int i, int j)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= i && i <= n && 0 <= j && j <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  (void)n;
  return p + i < p + j;
}
// end::source[]
