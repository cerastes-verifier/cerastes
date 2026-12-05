// expect: verified
// expect: native-ok
// mode: c23, c++20
// A heap array: allocate n ints, fill them, read one, free the block.
// tag::source[]
#include <cerastes.h>
#include <stdlib.h>

CERASTES_PURE bool filled(int k, const int *a, int m)
{
  return !(0 <= k && k < m) || a[k] == k;
}

int last_slot(int n)
    CERASTES_REQUIRES(1 <= n && n <= 100)
    CERASTES_ENSURES(r, r == -1 || r == n - 1)
{
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) {
    return -1;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(filled, p, i))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i] = i;
    i = i + 1;
  }
  int last = p[n - 1];
  free(p);
  return last;
}
// end::source[]
