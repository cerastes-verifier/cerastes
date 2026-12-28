// expect: verified
// expect: native-ok
// mode: c23, c++20
// tag::source[]
#include <cerastes.h>

int limit[4];

CERASTES_PURE bool positive_at(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] > 0;
}

void reset(void)
    CERASTES_REQUIRES(cerastes_owns(limit))
    CERASTES_ENSURES(cerastes_owns(limit) && cerastes_forall(positive_at, limit, 4))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4 && cerastes_forall(positive_at, limit, i))
  CERASTES_DECREASES(4 - i)
  while (i < 4) {
    limit[i] = 100;
    i = i + 1;
  }
}

int share(int total, int k)
    CERASTES_REQUIRES(0 <= total && 0 <= k && k < 4)
    CERASTES_REQUIRES(cerastes_reads(limit) && cerastes_forall(positive_at, limit, 4))
    CERASTES_ENSURES(cerastes_reads(limit))
{
  return total / limit[k];
}
// end::source[]
