// audit C-f e23_ptr_member_row: ps->m[1] through a parameter
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int mu(const int *a, const int *u, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n)) { return u == a ? a[0] : -1; }
struct T { int x; int m[2][3]; };
int ok(struct T *ps) CERASTES_REQUIRES(cerastes_owns(*ps)) CERASTES_ENSURES(x, cerastes_owns(*ps)) { int a[4] = {9, 1, 2, 3}; CERASTES_CHECK(mu(a, ps->m[1], 3) == -1); return a[0] + ps->x; }
int bad(struct T *ps) CERASTES_REQUIRES(cerastes_owns(*ps)) CERASTES_ENSURES(x, cerastes_owns(*ps)) { int a[4] = {9, 1, 2, 3}; CERASTES_CHECK(mu(a, ps->m[1], 3) == 9); /*W L7*/ return a[0] + ps->x; }
