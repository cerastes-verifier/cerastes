// audit C-f z06_req_apply_f1_check: F1-shaped clause in h; gi(a + 1, b, 3) in a check; expected: F L7 only
#include <cerastes.h>
CERASTES_PURE bool taut_idx(int i, const int *a, const int *b, int n) { return !(0 <= i && i < n) || a[i] >= b[a == b] || a[i] < b[a == b]; }
CERASTES_PURE int hi(const int *a, const int *b, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, 2) && 1 <= n && cerastes_forall(taut_idx, a, b, n)) { return a[0]; }
CERASTES_PURE int gi(const int *a, const int *b, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, 2) && 1 <= n && hi(a, b, n) >= 5) { return a[0]; }
int ok(void) { int a[4] = {9, 5, 6, 7}; int b[2] = {5, 5}; CERASTES_CHECK(gi(a + 1, b, 3) == 5); return a[0] + b[0]; }
int bad1(void) { int a[4] = {9, 5, 6, 7}; int b[2] = {5, 5}; CERASTES_CHECK(gi(a + 1, b, 3) == 9); /*W L7*/ return a[0] + b[0]; }
