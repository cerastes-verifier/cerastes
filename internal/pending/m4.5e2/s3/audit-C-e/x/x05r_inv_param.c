// audit C-d item 1 (X1); expected: R
#include <cerastes.h>
CERASTES_PURE bool ge_first(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= a[0]; }
CERASTES_PURE int minfirst(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(ge_first, a, n)) { return a[0]; }
int f(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && cerastes_forall(ge_first, p, n)) CERASTES_ENSURES(r, cerastes_reads_range(p, n)) { int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && minfirst(&p[1], n - 1) >= p[0]) CERASTES_DECREASES(3 - i) while (i < 3) { i++; }
  return p[0]; }
