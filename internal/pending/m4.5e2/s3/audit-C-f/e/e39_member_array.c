// audit C-f e39_member_array: s.a: an array member, bare
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int mu(const int *a, const int *u, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n)) { return u == a ? a[0] : -1; }
struct S { int x; int a[3]; };
int ok(void)  { int a[4] = {9, 1, 2, 3}; struct S s = {7, {1, 2, 3}}; CERASTES_CHECK(mu(a, s.a, 3) == -1); return a[0] + s.x; }
int bad(void)  { int a[4] = {9, 1, 2, 3}; struct S s = {7, {1, 2, 3}}; CERASTES_CHECK(mu(a, s.a, 3) == 9); /*W L7*/ return a[0] + s.x; }
