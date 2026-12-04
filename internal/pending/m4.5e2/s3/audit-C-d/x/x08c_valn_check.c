// audit C-d item 1 (X1); expected: F L7 L8 only
#include <cerastes.h>
CERASTES_PURE bool valn(int i, const int *a, const int *b, int n) { return !(0 <= i && i < n) || a != b || a[i] >= 100; }
CERASTES_PURE int pn(const int *a, const int *b, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(valn, a, b, n)) { return a[0]; }
int f(void) { int a[4] = {500, 1, 2, 3}; CERASTES_CHECK(pn(a + 1, a, 3) == 1); return a[0]; }
int g(void) { int a[4] = {500, 1, 2, 3}; int b[2] = {0, 0}; CERASTES_CHECK(pn(a + 1, b + 1, 3) == 1); return a[0] + b[0]; }
int h(void) { int a[4] = {500, 1, 2, 3}; CERASTES_CHECK(pn(a + 1, a + 1, 3) == 1); /*W: equal pointers, 1 >= 100 false*/ return a[0]; }
int k(void) { int a[4] = {500, 1, 2, 3}; CERASTES_CHECK(pn(a + 1, &a[1], 3) == 1); /*W: equal*/ return a[0]; }
