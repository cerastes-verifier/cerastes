// audit C-f z02_req_apply_inv: the same in a loop invariant; expected: F L7 L8 only
#include <cerastes.h>
CERASTES_PURE bool taut(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0 || a[i] < 0; }
CERASTES_PURE int hq(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(taut, a, n)) { return a[0]; }
CERASTES_PURE int gq(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && hq(a, n) >= 5) { return a[0]; }
int ok(void) { int a[4] = {9, 5, 6, 7}; int i = 0; CERASTES_INVARIANT(0 <= i && i <= 3 && gq(a + 1, 3) == 5) CERASTES_DECREASES(3 - i) while (i < 3) { i++; } return a[0]; }
int bad1(void) { int a[4] = {9, 5, 6, 7}; int i = 0; CERASTES_INVARIANT(0 <= i && i <= 3 && gq(a + 1, 3) == 9) CERASTES_DECREASES(3 - i) while (i < 3) { i++; } /*W L7*/ return a[0]; }
int bad2(void) { int a[4] = {9, 4, 6, 7}; int i = 0; CERASTES_INVARIANT(0 <= i && i <= 3 && gq(a + 1, 3) == 4) CERASTES_DECREASES(3 - i) while (i < 3) { i++; } /*W L8*/ return a[0]; }
