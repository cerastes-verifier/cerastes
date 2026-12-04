// audit C-d item 1 (X1): a pointer value at an offset inside the index of an unindexed read; expected: R (X1: the unindexed read is of the pointer at the offset)
#include <cerastes.h>
CERASTES_PURE bool gidx(int i, const int *a, const int *b, int n) { return !(0 <= i && i < n) || a[i] >= b[a == b]; }
CERASTES_PURE int mi(const int *a, const int *b, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, 2) && 1 <= n && cerastes_forall(gidx, a, b, n)) { return a[0]; }
int f(void) { int a[3] = {5, 6, 7}; int b[3] = {0, 5, 5}; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && mi(a, b + 1, 3) == 5) CERASTES_DECREASES(3 - i) while (i < 3) { i++; }
  return a[0] + b[0]; }
