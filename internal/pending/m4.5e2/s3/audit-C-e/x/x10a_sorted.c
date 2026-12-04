// audit C-d item 1 (X1); expected: F L7 L8 only
#include <cerastes.h>
CERASTES_PURE bool up(int i, const int *a, int n) { return !(0 <= i && i < n - 1) || a[i] <= a[i + 1]; }
CERASTES_PURE int sortedfirst(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(up, a, n)) { return a[0]; }
int f(void) { int a[4] = {9, 1, 2, 3}; CERASTES_CHECK(sortedfirst(a + 1, 3) == 1); return a[0]; }
int f2(void) { int a[4] = {9, 1, 2, 3}; CERASTES_CHECK(sortedfirst(&a[2], 2) == 2); return a[0]; }
int g(void) { int a[4] = {0, 3, 2, 3}; CERASTES_CHECK(sortedfirst(a + 1, 3) == 3); /*W: a[1] > a[2]; a[0] <= a[1]*/ return a[0]; }
int h(void) { int a[4] = {1, 2, 3, 0}; CERASTES_CHECK(sortedfirst(a + 1, 3) == 2); /*W: a[2] > a[3]; right if the offset were dropped with n = 3*/ return a[0]; }
