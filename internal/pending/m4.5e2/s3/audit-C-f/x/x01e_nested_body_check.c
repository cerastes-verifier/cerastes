// audit C-d item 1 (X1); expected: V?
#include <cerastes.h>
CERASTES_PURE bool ge_first(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= a[0]; }
CERASTES_PURE int minfirst(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(ge_first, a, n)) { return a[0]; }
CERASTES_PURE int h(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && n == 1) { return minfirst(a, n); }
int f(void) { int a[4] = {9, 1, 2, 3}; CERASTES_CHECK(h(a + 1, 1) == 1); return a[0]; }
int g(void) { int a[4] = {9, 1, 2, 3}; CERASTES_CHECK(h(a + 1, 1) == 9); /*W*/ return a[0]; }
