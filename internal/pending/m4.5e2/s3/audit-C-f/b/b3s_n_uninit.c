// audit C-c A.3: a pure application at an offset in a loop invariant: the interval frame, the flags, preservation. W-marked lines must fail
#include <cerastes.h>
CERASTES_PURE int first(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n) { return a[0]; }
CERASTES_PURE int lastof(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n) { return a[n - 1]; }
int n_uninit(void) { int a[4]; int i = 0; a[0] = 1; a[1] = 2; a[2] = 3;
  CERASTES_INVARIANT(0 <= i && i <= 3 && (lastof(a + 1, 3) == 4 || i >= 0)) /*W*/
  CERASTES_DECREASES(3 - i) while (i < 3) { i++; }
  return a[0]; }
