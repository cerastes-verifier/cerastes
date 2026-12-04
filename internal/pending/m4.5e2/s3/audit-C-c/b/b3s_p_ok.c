// audit C-c A.3: a pure application at an offset in a loop invariant: the interval frame, the flags, preservation. W-marked lines must fail
#include <cerastes.h>
CERASTES_PURE int first(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n) { return a[0]; }
CERASTES_PURE int lastof(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n) { return a[n - 1]; }
int p_ok(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p + 1, n) && 2 <= n && n <= 100 && p[1] == 3) CERASTES_ENSURES(r, cerastes_reads_range(p + 1, n))
{ int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && first(p + 1, n) == 3 && (lastof(p + 2, n - 1) == 7 || i >= 0)) CERASTES_DECREASES(n - i) while (i < n) { i++; }
  return 0; }
