// audit C-d item 1 (X1); expected: F L6 L7 only
#include <cerastes.h>
CERASTES_PURE bool inc_pos(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] + 1 > 0; }
CERASTES_PURE int pinc(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(inc_pos, a, n)) { return a[0]; }
int f(void) { int a[4] = {2147483647, 1, 2, 3}; CERASTES_CHECK(pinc(a + 1, 3) == 1); return a[0]; }
int g(void) { int a[4] = {0, 1, 2, 2147483647}; CERASTES_CHECK(pinc(a + 1, 3) == 1); /*W: a[3] + 1 overflows*/ return a[0]; }
int h(void) { int a[4] = {0, 1, 2, -1}; CERASTES_CHECK(pinc(a + 1, 3) == 1); /*W: a[3] + 1 > 0 false*/ return a[0]; }
