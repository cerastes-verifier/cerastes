// audit C-e: the address of a member of an element (check); a MemberAddr over an ElemAddr: an older refusal or F L7 only
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int mn(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n)) { return a[0]; }
struct P { int x; int y; };
int ok(void) { struct P ps[2] = {{1, 2}, {3, 4}}; CERASTES_CHECK(mn(&ps[1].x, 1) == 3); return ps[0].x; }
int bad(void) { struct P ps[2] = {{1, 2}, {3, 4}}; CERASTES_CHECK(mn(&ps[1].x, 1) == 1); /*W L7*/ return ps[0].x; }
