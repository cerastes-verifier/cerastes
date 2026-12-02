// expect: verified
// expect: native-ok
// mode: c23, c++20
// tag::source[]
#include <cerastes.h>

int fill(int n)
    CERASTES_REQUIRES(0 <= n && n <= 3)
    CERASTES_ENSURES(r, r == n)
{
  int a[3] = {1, 2, 3};
  int *q = a;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_INVARIANT(q == &a[i])
  CERASTES_DECREASES(n - i)
  while (i < n) {
    *q = 7;
    q++;
    i += 1;
  }
  CERASTES_CHECK(q == &a[n]);
  return i;
}
// end::source[]
