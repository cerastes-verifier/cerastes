// audit C-d item 1 (X1); expected: V then F L6
#include <cerastes.h>
CERASTES_PURE bool le_pair(int i, const int *a, const int *b, int n) { return !(0 <= i && i < n) || a[i] <= b[i]; }
CERASTES_PURE int m3(const int *a, const int *b, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, n) && 1 <= n && cerastes_forall(le_pair, a, b, n)) { return a[0]; }
int f(void) { int a[4] = {9, 1, 2, 3}; int b[5] = {0, 0, 1, 2, 3}; CERASTES_CHECK(m3(a + 1, b + 2, 3) == 1); return a[0] + b[0]; }
int g(void) { int a[4] = {0, 1, 2, 3}; int b[5] = {0, 1, 1, 2, 3}; CERASTES_CHECK(m3(a + 1, b + 1, 3) == 1); /*W: a[3] = 3 > b[3] = 2; right with offsets (1, 2) or (0, 1)*/ return a[0] + b[0]; }
