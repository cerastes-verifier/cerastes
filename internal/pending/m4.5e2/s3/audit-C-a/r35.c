// audit C-a item 8: &q[1] as a value in a loop's decreases
#include <cerastes.h>
#include <stddef.h>
CERASTES_PURE bool same(int i, const int *a, int n, int t) { return !(0 <= i && i < n) || a[i] >= t; }
int r35(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 3) CERASTES_ENSURES(r, cerastes_owns_range(p, n)) {
  int *q = p; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES((&q[1] == p) ? n - i : n - i)
  while (i < n) { i++; }
  return 0; }
