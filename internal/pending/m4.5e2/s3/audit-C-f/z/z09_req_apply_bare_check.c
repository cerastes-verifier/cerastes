// audit C-f z09_req_apply_bare_check: control: gq(a, 3) bare; expected: F L7 only
#include <cerastes.h>
CERASTES_PURE bool taut(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0 || a[i] < 0; }
CERASTES_PURE int hq(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(taut, a, n)) { return a[0]; }
CERASTES_PURE int gq(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && hq(a, n) >= 5) { return a[0]; }
int ok(void) { int a[3] = {5, 6, 7}; CERASTES_CHECK(gq(a, 3) == 5); return a[0]; }
int bad1(void) { int a[3] = {5, 6, 7}; CERASTES_CHECK(gq(a, 3) == 9); /*W L7*/ return a[0]; }
