// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 19, "Amended by S11", 19c (residual 3): a range parameter whose base may be null (`a == NULL || cerastes_owns_range(a, m)`), used in the loop beside a `malloc`'d block: the range test of the whole-block place is decided (a true guard gives a non-null base and a share of its liveness cell, which the block's holder holds whole), so the loop keeps both places. It pins the argument; S11 changes no outcome here
// Pre-registered from S11 table T-C (build/s11/s1/tc-report.md), before any run of this file
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
int f(int *a, int m, int n)
    CERASTES_REQUIRES(0 <= m && m <= 100 && 1 <= n && n <= 100 && (a == NULL || cerastes_owns_range(a, m)))
    CERASTES_ENSURES(r, (a == NULL || cerastes_owns_range(a, m)))
{
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) {
    return -1;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i] = 1;
    if (a != NULL && i < m) {
      a[i] = 2;
    }
    i++;
  }
  free(p);
  return 0;
}
