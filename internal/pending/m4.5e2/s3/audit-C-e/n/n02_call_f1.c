// audit C-e: the same with F1 clause; expected: F L7 L8 only
#include <cerastes.h>
CERASTES_PURE bool gidx(int i, const int *a, const int *b, int n) { return !(0 <= i && i < n) || a[i] >= b[a == b]; }
CERASTES_PURE int mi(const int *a, const int *b, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, 2) && 1 <= n && cerastes_forall(gidx, a, b, n)) { return a[0]; }
int fi(const int *a, const int *b, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, 2) && 1 <= n && cerastes_forall(gidx, a, b, n) && mi(a, b, n) >= 5) CERASTES_ENSURES(r, cerastes_reads_range(a, n) && cerastes_reads_range(b, 2) && r == mi(a, b, n)) { (void)n; (void)b; return a[0]; }
int ok(void) { int a[4] = {9, 5, 6, 7}; int b[2] = {5, 5}; int r = fi(a + 1, b, 3); CERASTES_CHECK(r == 5); return r; }
int bad1(void) { int a[4] = {9, 4, 6, 7}; int b[2] = {5, 5}; int r = fi(a + 1, b, 3); /*W L7*/ return r; }
int bad2(void) { int a[4] = {9, 5, 6, 7}; int b[2] = {5, 5}; int r = fi(&a[1], b, 3); CERASTES_CHECK(r == 9); /*W L8*/ return r; }
