// audit C-f z05_req_apply_f2_b_check: F2-shaped clause; the offset on the unindexed pointer: gg(a, b + 1, 3); expected: F L7 only
#include <cerastes.h>
CERASTES_PURE bool taut_b0(int i, const int *a, const int *b, int n) { return !(0 <= i && i < n) || a[i] >= b[0] || a[i] < b[0]; }
CERASTES_PURE int hh(const int *a, const int *b, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, n) && 1 <= n && cerastes_forall(taut_b0, a, b, n)) { return a[0]; }
CERASTES_PURE int gg(const int *a, const int *b, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, n) && 1 <= n && hh(a, b, n) >= 5) { return a[0]; }
int ok(void) { int a[3] = {5, 6, 7}; int b[4] = {9, 5, 0, 0}; CERASTES_CHECK(gg(a, b + 1, 3) == 5); return a[0] + b[0]; }
int bad1(void) { int a[3] = {5, 6, 7}; int b[4] = {9, 5, 0, 0}; CERASTES_CHECK(gg(a, b + 1, 3) == 9); /*W L7*/ return a[0] + b[0]; }
