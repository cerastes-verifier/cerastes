// audit C-e: an ordinary call at an offset of a function whose contract applies a quantified callee to its bare formals (F2 clause); expected: F L7 L8 only
#include <cerastes.h>
CERASTES_PURE bool ge_b0(int i, const int *a, const int *b, int n) { return !(0 <= i && i < n) || a[i] >= b[0]; }
CERASTES_PURE int m2(const int *a, const int *b, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, n) && 1 <= n && cerastes_forall(ge_b0, a, b, n)) { return a[0]; }
int fm(const int *a, const int *b, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, n) && 1 <= n && cerastes_forall(ge_b0, a, b, n) && m2(a, b, n) >= 5) CERASTES_ENSURES(r, cerastes_reads_range(a, n) && cerastes_reads_range(b, n) && r == m2(a, b, n)) { (void)n; (void)b; return a[0]; }
int ok(void) { int a[4] = {9, 5, 6, 7}; int b[3] = {5, 0, 0}; int r = fm(a + 1, b, 3); CERASTES_CHECK(r == 5); return r; }
int bad1(void) { int a[4] = {9, 4, 6, 7}; int b[3] = {5, 0, 0}; int r = fm(a + 1, b, 3); /*W L7*/ return r; }
int bad2(void) { int a[4] = {9, 5, 6, 7}; int b[3] = {5, 0, 0}; int r = fm(&a[1], b, 3); CERASTES_CHECK(r == 9); /*W L8*/ return r; }
