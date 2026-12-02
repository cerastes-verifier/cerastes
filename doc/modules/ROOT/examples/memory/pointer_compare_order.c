// expect: verified
// expect: native-ok
// mode: c23, c++20
// tag::source[]
#include <cerastes.h>

long between(int *p, int n, int i, int j)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= i && i <= j && j <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == j - i)
{
  (void)n;
  int *a = p + i;
  int *b = p + j;
  if (a <= b) {
    return b - a;
  }
  return -1;
}
// end::source[]
