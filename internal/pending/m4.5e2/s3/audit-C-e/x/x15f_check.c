// audit C-d item 1 (X1): a pointer value at an offset inside the index of an unindexed read; expected: exit 3 (the check backstop)
#include <cerastes.h>
CERASTES_PURE bool gidx(int i, const int *a, const int *b, int n) { return !(0 <= i && i < n) || a[i] >= b[a == b]; }
CERASTES_PURE int mi(const int *a, const int *b, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, 2) && 1 <= n && cerastes_forall(gidx, a, b, n)) { return a[0]; }
int f(void) { int a[4] = {9, 5, 6, 7}; int b[2] = {5, 5}; CERASTES_CHECK(mi(a + 1, b, 3) == 5); return a[0] + b[0]; }
