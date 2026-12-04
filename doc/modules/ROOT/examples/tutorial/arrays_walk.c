// expect: verified
// expect: native-ok
// mode: c23, c++20
// A walk over a range with a pointer: the invariant ties the pointer to a counter, `q == a + i`.
// tag::source[]
#include <cerastes.h>

CERASTES_PURE bool zero_at(int k, const int *p, int m)
{
  return !(0 <= k && k < m) || p[k] == 0;
}

void zero(int *a, int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n >= 0)
    CERASTES_ENSURES(cerastes_owns_range(a, n) && cerastes_forall(zero_at, a, n))
{
  int *q = a;
  int i = 0;
  CERASTES_INVARIANT(q == a + i && 0 <= i && i <= n && cerastes_forall(zero_at, a, i))
  CERASTES_DECREASES(n - i)
  for (; i < n; i++, q++) {
    *q = 0;
  }
}
// end::source[]
