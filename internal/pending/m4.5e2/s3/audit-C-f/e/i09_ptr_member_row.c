// audit C-f i09_ptr_member_row: ps->m[1] in a loop invariant
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int mu(const int *a, const int *u, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n)) { return u == a ? a[0] : -1; }
struct T { int x; int m[2][3]; };
int ok(struct T *ps) CERASTES_REQUIRES(cerastes_owns(*ps)) CERASTES_ENSURES(x, cerastes_owns(*ps)) { int a[4] = {9, 1, 2, 3}; int i = 0; CERASTES_INVARIANT(0 <= i && i <= 3 && mu(a, ps->m[1], 3) == -1) CERASTES_DECREASES(3 - i) while (i < 3) { i++; } return a[0] + ps->x; }
int bad(struct T *ps) CERASTES_REQUIRES(cerastes_owns(*ps)) CERASTES_ENSURES(x, cerastes_owns(*ps)) { int a[4] = {9, 1, 2, 3}; int i = 0; CERASTES_INVARIANT(0 <= i && i <= 3 && mu(a, ps->m[1], 3) == 9) CERASTES_DECREASES(3 - i) while (i < 3) { i++; } /*W L7*/ return a[0] + ps->x; }
