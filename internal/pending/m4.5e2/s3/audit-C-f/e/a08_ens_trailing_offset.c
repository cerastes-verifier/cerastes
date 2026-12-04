// audit C-f a08_ens_trailing_offset: ec(a, b + 1, 3): rejected
#include <cerastes.h>
CERASTES_PURE bool pe(int i, const int *a, const int *u, int n) { return !(0 <= i && i < n) || a[i] >= 0 || a[i] < 0 || u == a; }
CERASTES_PURE int ec(const int *a, const int *u, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n) CERASTES_ENSURES(r, cerastes_forall(pe, a, u, n)) { return u == a ? a[0] : -1; }
int ok(void)  { int a[4] = {9, 1, 2, 3}; int b[3] = {1, 2, 3}; CERASTES_CHECK(ec(a, b + 1, 3) == -1); return a[0] + b[0]; }
int bad(void)  { int a[4] = {9, 1, 2, 3}; int b[3] = {1, 2, 3}; CERASTES_CHECK(ec(a, b + 1, 3) == 9); /*W L6*/ return a[0] + b[0]; }
