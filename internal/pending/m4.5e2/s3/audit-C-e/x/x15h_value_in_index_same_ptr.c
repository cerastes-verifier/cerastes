// audit C-d item 1 (X1): a pointer value at an offset inside the index of an unindexed read; expected: R at the definition or X1
#include <cerastes.h>
CERASTES_PURE bool gs(int i, const int *a, const int *b, int n) { return !(0 <= i && i < n) || a[i] >= b[b == a]; }
CERASTES_PURE int ms(const int *a, const int *b, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, 2) && 1 <= n && cerastes_forall(gs, a, b, n)) { return a[0]; }
int f(void) { int a[4] = {9, 5, 6, 7}; int b[2] = {5, 5}; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && ms(a + 1, b, 3) == 5) CERASTES_DECREASES(3 - i) while (i < 3) { i++; }
  return a[0] + b[0]; }
