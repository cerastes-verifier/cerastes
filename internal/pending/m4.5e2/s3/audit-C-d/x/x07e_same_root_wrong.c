// audit C-d item 1 (X1); expected: F L5 L6
#include <cerastes.h>
CERASTES_PURE bool ge_b0(int i, const int *a, const int *b, int n) { return !(0 <= i && i < n) || a[i] >= b[0]; }
CERASTES_PURE int m2(const int *a, const int *b, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, n) && 1 <= n && cerastes_forall(ge_b0, a, b, n)) { return a[0]; }
int f(void) { int a[4] = {6, 5, 6, 7}; CERASTES_CHECK(m2(a + 1, a, 3) == 5); /*W: b[0] is a[0] = 6 > 5; right if b[0] were read at a[1]*/ return a[0]; }
int g(void) { int a[4] = {5, 9, 6, 4}; CERASTES_CHECK(m2(a + 1, a, 3) == 9); /*W: a[3] = 4 < 5*/ return a[0]; }
