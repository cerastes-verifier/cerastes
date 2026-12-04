// audit C-d item 1 (X1); expected: F L5 L6
#include <cerastes.h>
CERASTES_PURE bool ge_b0(int i, const int *a, const int *b, int n) { return !(0 <= i && i < n) || a[i] >= b[0]; }
CERASTES_PURE int m2s(const int *a, const int *b, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, n) && 1 <= n && cerastes_forall(ge_b0, b, a, n)) { return a[0]; }
int f(void) { int a[3] = {6, 0, 0}; int b[4] = {9, 5, 6, 7}; CERASTES_CHECK(m2s(a, b + 1, 3) == 6); /*W: b[1] = 5 < a[0] = 6*/ return a[0] + b[0]; }
int g(void) { int a[3] = {5, 0, 0}; int b[4] = {5, 5, 6, 4}; CERASTES_CHECK(m2s(a, b + 1, 3) == 5); /*W: b[3] = 4 < 5; right if the offset were dropped*/ return a[0] + b[0]; }
