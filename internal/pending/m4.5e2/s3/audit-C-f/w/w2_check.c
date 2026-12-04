// audit C-e: the check workaround, a pointer variable set to a + 1; expected: F L7 L8 L9 only
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int mn(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n)) { return a[0]; }
int ok(void) { int a[4] = {9, 1, 2, 3}; const int *q = a + 1; CERASTES_CHECK(mn(q, 3) == 1); return a[0]; }
int ok2(void) { int a[4] = {-9, 1, 2, 3}; const int *q = a + 1; CERASTES_CHECK(mn(q, 3) == 1); return a[0]; }
int bad1(void) { int a[4] = {9, 1, 2, 3}; const int *q = a + 1; CERASTES_CHECK(mn(q, 3) == 9); /*W L7*/ return a[0]; }
int bad2(void) { int a[4] = {9, 1, -2, 3}; const int *q = a + 1; CERASTES_CHECK(mn(q, 3) == 1); /*W L8: a[2] < 0*/ return a[0]; }
int bad3(void) { int a[4] = {9, 1, 2, 3}; const int *q = a + 2; CERASTES_CHECK(mn(q, 3) == 2); /*W L9: past the end*/ return a[0]; }
int ok3(void) { int a[4] = {9, 1, 2, 3}; const int *q = &a[1]; CERASTES_CHECK(mn(q, 3) == 1); return a[0]; }
