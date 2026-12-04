// audit C-d item 1 (X1); expected: F L5 L6 L7 L8
#include <cerastes.h>
CERASTES_PURE bool val(int i, const int *a, const int *b, int n) { return !(0 <= i && i < n) || (a == b ? a[i] >= 0 : a[i] >= 100); }
CERASTES_PURE int pv(const int *a, const int *b, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(val, a, b, n)) { return a[0]; }
int f(void) { int a[4] = {500, 1, 2, 3}; CERASTES_CHECK(pv(a + 1, a, 3) == 1); /*W: the pointers differ, 1 >= 100 false*/ return a[0]; }
int g(void) { int a[4] = {500, 1, 2, 3}; CERASTES_CHECK(pv(a, a + 1, 3) == 500); /*W: differ*/ return a[0]; }
int h(void) { int a[4] = {500, 1, 2, 3}; CERASTES_CHECK(pv(a + 1, a + 2, 3) == 1); /*W: differ*/ return a[0]; }
int k(void) { int a[4] = {500, 1, 2, 3}; int b[4] = {0, 0, 0, 0}; CERASTES_CHECK(pv(a + 1, b + 1, 3) == 1); /*W: two arrays*/ return a[0] + b[0]; }
