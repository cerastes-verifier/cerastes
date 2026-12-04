// audit C-e: an array member, bare (check); not at an offset: an older refusal or F L7 only
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int mn(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n)) { return a[0]; }
struct S { int x; int a[3]; };
int ok(void) { struct S s = {9, {1, 2, 3}}; CERASTES_CHECK(mn(s.a, 3) == 1); return s.x; }
int bad(void) { struct S s = {9, {1, 2, 3}}; CERASTES_CHECK(mn(s.a, 3) == 9); /*W L7*/ return s.x; }
