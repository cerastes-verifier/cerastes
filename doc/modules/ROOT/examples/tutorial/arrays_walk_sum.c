// expect: verified
// expect: native-ok
// mode: c23, c++20
// A read walk: the caller's bound on each element keeps the running sum in range.
// tag::source[]
#include <cerastes.h>

CERASTES_PURE bool small_at(int k, const int *p, int m)
{
  return !(0 <= k && k < m) || (0 <= p[k] && p[k] <= 10);
}

int sum(const int *a, int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && 0 <= n && n <= 100 && cerastes_forall(small_at, a, n))
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && 0 <= r && r <= 10 * n)
{
  const int *q = a;
  int i = 0;
  int s = 0;
  CERASTES_INVARIANT(q == a + i && 0 <= i && i <= n && 0 <= s && s <= 10 * i)
  CERASTES_DECREASES(n - i)
  for (; i < n; i++, q++) {
    s += *q;
  }
  return s;
}
// end::source[]
