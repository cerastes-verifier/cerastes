// audit C-d item 1 (X1); expected: F L6, L7
#include <cerastes.h>
CERASTES_PURE bool ge_first(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= a[0]; }
CERASTES_PURE bool eq7(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] == 7; }
CERASTES_PURE int pe(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(eq7, a, n)) CERASTES_ENSURES(r, cerastes_forall(ge_first, a, n)) { return a[0]; }
int f(void) { int a[4] = {7, 7, 7, 8}; CERASTES_CHECK(pe(a + 1, 3) == 7); /*W: a[3] is 8*/ return a[0]; }
int g(void) { int a[4] = {9, 7, 7, 7}; CERASTES_CHECK(pe(a + 1, 3) == 9); /*W: value*/ return a[0]; }
