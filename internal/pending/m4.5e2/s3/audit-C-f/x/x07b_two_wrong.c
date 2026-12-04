// audit C-d item 1 (X1); expected: F L5 L6 L7
#include <cerastes.h>
CERASTES_PURE bool ge_b0(int i, const int *a, const int *b, int n) { return !(0 <= i && i < n) || a[i] >= b[0]; }
CERASTES_PURE int m2(const int *a, const int *b, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, n) && 1 <= n && cerastes_forall(ge_b0, a, b, n)) { return a[0]; }
int f(void) { int a[4] = {9, 5, 6, 7}; int b[3] = {6, 0, 0}; CERASTES_CHECK(m2(a + 1, b, 3) == 5); /*W: 5 >= 6 is false*/ return a[0] + b[0]; }
int g(void) { int a[4] = {4, 5, 6, 7}; int b[3] = {5, 0, 0}; CERASTES_CHECK(m2(a + 1, b, 3) == 4); /*W: value is a[1] = 5*/ return a[0] + b[0]; }
int h(void) { int a[4] = {9, 9, 9, 1}; int b[3] = {5, 0, 0}; CERASTES_CHECK(m2(a + 1, b, 3) == 9); /*W: a[3] = 1 < 5; right if the offset were dropped and n were 3*/ return a[0] + b[0]; }
